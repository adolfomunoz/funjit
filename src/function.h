#pragma once
#include <memory>
#include <functional>
#include <tuple>
#include <type_traits>
#include <concepts>
#include "op.h"
#include "type.h"
#include "generic.h"
#include "typeinfo-fwd.h"

namespace funjit {


/**
 * @brief This is going to represent a function in our JIT compiler. 
 * 
 * This is what the user sees. However, this follows a PIMPL pattern, 
 * so the actual implementation is hidden in Op. 
 * This allows us to have different internal implementations that are 
 * hidden from the user
 * 
 * This is never used directly: we create specializations for different numbers of parameters, and the user
 * 
 * @tparam T The parameter pack of a function. The rightmost type is the
 * return type, and the rest are the parameter types.
 */
template<typename ... T>
class Function {
    const std::shared_ptr<Op> op;
public:
    Function& operator=(const Function&) = delete;
};

// A deferred argument expression belongs to the caller's generic scope.
class ScopedArgument : public Op {
    std::shared_ptr<Op> expression;
    GeneticTypeMapping caller;
public:
    ScopedArgument(const std::shared_ptr<Op>& expression, const GeneticTypeMapping& caller)
        : expression(expression), caller(caller) {}

    std::string accept(Generator& gen, const std::vector<const Generable*>& args,
                       const GeneticTypeMapping&) const override {
        return expression->accept(gen, args, caller);
    }
};

// Generation may invoke the builder repeatedly. Each expansion must describe
// the same computation for equivalent inputs, and referenced captures must
// remain valid through every expansion. See ../doc/defining-functions.md.
template<typename F, typename R, typename... Args>
class UserFunction : public Op {
    F func;

    template<typename Arg>
    static void bind(GeneticTypeMapping& local, const Generable& value,
                     const GeneticTypeMapping& caller) {
        if constexpr (requires { Arg::generic_name(); }) {
            const auto name = Arg::generic_name();
            const auto type = value.type(caller);
            if (type == "generic" || type == "unknown") return;
            auto [it, inserted] = local.emplace(name, type);
            if (!inserted && it->second != type)
                throw std::invalid_argument("Conflicting types for generic " + name);
        }
    }

    static std::shared_ptr<Op> argument(const Generable& value, const GeneticTypeMapping& caller) {
        if (caller.empty() || value.get_op()->is_simple()) return value.get_op();
        return std::make_shared<ScopedArgument>(value.get_op(), caller);
    }
public:
// Helper function that uses a parameter pack expansion (Is...) to unpack the vector
    template<size_t... Is>
    std::string generate_with_tuple(Generator& gen, const std::vector<const Generable*>& args, const GeneticTypeMapping& mapping, std::index_sequence<Is...>) const {
        GeneticTypeMapping local;
        (bind<Args>(local, *args[Is], mapping), ...);
        return func(Args(argument(*args[Is], mapping))...).get_op()->accept(gen, {}, local);
    }

public:
    UserFunction(const F& func) : func(func) {}
    UserFunction(F&& func) : func(std::move(func)) {}
    virtual ~UserFunction() = default;

    std::string accept(Generator& gen, const std::vector<const Generable*>& args, const GeneticTypeMapping& mapping) const override {
        // Create an index sequence matching the number of arguments (e.g., 0, 1, 2...)
        return generate_with_tuple(gen, args, mapping, std::make_index_sequence<sizeof...(Args)>{});
    }
};

template<typename P1>
class Curried : public Op {
    std::shared_ptr<Op> func;
    unsigned int num_args;
    P1 arg1;
public:
    Curried(const std::shared_ptr<Op>& func, unsigned int num_args, const P1& arg1) : 
            func(func), num_args(num_args), arg1(arg1) { }


    std::string accept(Generator& gen, const std::vector<const Generable*>& args, const GeneticTypeMapping& mapping) const override {
        if (args.size() != num_args) {
            throw std::invalid_argument("Expected " + std::to_string(num_args) + " arguments, but got " + std::to_string(args.size()));
        }
        std::vector<const Generable*> new_args = {&arg1};
        new_args.insert(new_args.end(), args.begin(), args.end());
        return func->accept(gen, new_args, mapping);
    }
};

template<typename T>
struct isConcreteFunction : public std::false_type {};

/**
 * @brief Concept that verifies a class cleanly and publicly inherits 
 * from the Type<Self> CRTP base class so it is a concrete funjit type.
 * It also checks for concrete functions.
 */
template<typename T>
concept ConcreteType = std::derived_from<T, Type<T>> || isConcreteFunction<T>::value;

template<typename... Args>
struct isConcreteFunction<Function<Args...>>
    : std::bool_constant<(ConcreteType<Args> && ...)> {};

template<typename T>
struct isGenericFunction : public std::false_type {};


/**
 * @brief Concept that verifies a class cleanly and publicly inherits 
 * from the Generic base class so it represents a generic funjit type. Also checks
 * for generic functions.
 */
template<typename T>
concept GenericType = std::derived_from<T, Generic> || isGenericFunction<T>::value;

template<typename... Args>
struct isGenericFunction<Function<Args...>>
    : std::bool_constant<(GenericType<Args> || ...)> {};

template<typename T>
concept FunjitType = ConcreteType<T> || GenericType<T>;


template<typename From, typename To, typename T>
struct replacement {
    using type = T; // Default: From is concrete or lists exhausted — nothing to replace
};

//I have realized that I need to transform generics into generics as well so I remove the
// requirement of ConcreteType<To> in the next specializations
template<typename From, typename To>
requires (GenericType<From> && (!isGenericFunction<From>::value))
struct replacement<From, To, From> {
    using type = To; // Replace From with To
};

//The same than above but with a typeclass for the generic parameter
template<template<typename> typename Typeclass, typename From, typename To>
requires (GenericType<From> && (!isGenericFunction<From>::value))
struct replacement<Typeclass<From>, To, Typeclass<From>> {
    using type = To;

    //Tests the constraint with a static assert (only for concrete substitutions; generic-to-generic is always valid):
    static_assert(!ConcreteType<To> || Typeclass<From>::template satisfies<To>, "Type substitution error: Provided type does not satisfy the typeclass constraint.");
};

template<typename From, typename To, typename... Args>
requires (GenericType<From> && (!isGenericFunction<From>::value))
struct replacement<From, To, Function<Args...>> {
    using type = Function<typename replacement<From, To, Args>::type...>;
};

//The same than above but with a typeclass for the generic parameter
template<template<typename> typename Typeclass, typename From, typename To, typename... Args>
requires (GenericType<From> && (!isGenericFunction<From>::value))
struct replacement<Typeclass<From>, To, Function<Args...>> {
    using type = Function<typename replacement<Typeclass<From>, To, Args>::type...>;

    //Tests the constraint with a static assert (only for concrete substitutions; generic-to-generic is always valid):
    static_assert(!ConcreteType<To> || Typeclass<From>::template satisfies<To>, "Type substitution error: Provided type does not satisfy the typeclass constraint.");
};


template<typename Arg1, typename Arg2, typename T, typename... Args1, typename... Args2>
requires (GenericType<Arg1>)
struct replacement<Function<Arg1, Args1...>, Function<Arg2, Args2...>, T> {
    using type = 
        replacement<Arg1, Arg2, typename replacement<Function<Args1...>, Function<Args2...>, T>::type>::type;
};

template<typename Arg1, typename Arg2, typename T, typename... Args1, typename... Args2>
requires (ConcreteType<Arg1>)
struct replacement<Function<Arg1, Args1...>, Function<Arg2, Args2...>, T> {
    using type = 
        typename replacement<Function<Args1...>, Function<Args2...>, T>::type;
};

// Base case: both Function argument lists exhausted — nothing left to replace
template<typename Arg1, typename R1, typename Arg2, typename R2, typename T>
struct replacement<Function<Arg1, R1>, Function<Arg2, R2>, T> {
    using type = typename replacement<R1, R2, typename replacement<Arg1, Arg2, T>::type>::type;
};

template<typename R, typename T>
struct function_bridge {};

template<typename T> struct is_function : std::false_type {};
template<typename... Args> struct is_function<Function<Args...>> : std::true_type {};
template<typename R, typename T> struct is_function<function_bridge<R, T>> : std::true_type {};

template<typename T>
Signature signature_of() {
    const auto name = TypeInfo<T>::name();
    if constexpr (requires { typename T::arguments_tuple; }) {
        return [&]<typename... Params>(std::tuple<Params...>*) {
            return Signature{name, {signature_of<Params>()...}, TypeInfo<typename T::return_type>::name()};
        }(static_cast<typename T::arguments_tuple*>(nullptr));
    } else {
        return {name, {}, name};
    }
}

// Specialization for functions with one parameter
template<typename P, typename R>
requires (FunjitType<P> && FunjitType<R>)
class Function<P, R> : public Generable {
    const std::shared_ptr<Op> op;
public:
    Function& operator=(const Function&) = delete;

    using return_type = R;
    using arguments_tuple = std::tuple<P>;
    Signature signature() const override { return signature_of<Function>(); }

    const std::shared_ptr<Op>& get_op() const { 
        return op; 
    }

    template<typename F>
    requires std::is_invocable_r_v<R, F, P> && (!is_function<std::decay_t<F>>::value)
    Function(F&& func) :
        op(std::make_shared<UserFunction<std::decay_t<F>, R, P>>(std::forward<F>(func))) {}

    Function(const std::shared_ptr<Op>& op) : 
        op(op) {}

    Function(const Function<P,R>& that) : 
        op(that.op) {}

    std::string generate(Generator& gen, const GeneticTypeMapping& mapping) const override {
        throw std::logic_error("Cannot generate a bare function value without arguments");
    }

    std::string generate(Generator& gen, const P& arg) const { return op->accept(gen, {&arg}, {});}
    
    R operator()(const P& arg) const requires (ConcreteType<P>){ 
        return R(std::make_shared<Curried<P>>(op, 0, arg));
    }

    template<typename T>
    typename replacement<P, T, R>::type operator()(const T& arg) const requires (GenericType<P>) {
        return typename replacement<P, T, R>::type(
            std::make_shared< Curried<T> >(op, 0, arg)
        );
    }
    
    std::string type(const GeneticTypeMapping& = {}) const override { return TypeInfo<Function<P, R>>::name(); }

};



template<typename R, typename P1, typename... Args>
struct function_bridge<R, std::tuple<P1, Args...>> : public Generable {
protected:
    const std::shared_ptr<Op> op;
public:
    function_bridge& operator=(const function_bridge&) = delete;

    const std::shared_ptr<Op>& get_op() const { return op; }

    template<typename F>
    requires 
//        ((ConcreteType<Function> && std::is_invocable_r_v<R, F, P1, Args...>)
//        || GenericType<Function>) && (!is_function<std::decay_t<F>>::value)
        std::is_invocable_r_v<R, F, P1, Args...> && (!is_function<std::decay_t<F>>::value)
    function_bridge(F&& func) :
        op(std::make_shared<UserFunction<std::decay_t<F>, R, P1, Args...>>(std::forward<F>(func))) {}
    
        function_bridge(const std::shared_ptr<Op>& op) : 
        op(op) {}

    function_bridge(const function_bridge<R, std::tuple<P1, Args...>>& that) : 
        op(that.op) {}

    std::string generate(Generator& gen, const GeneticTypeMapping& mapping) const override {
        throw std::logic_error("Cannot generate a bare function value without arguments");
    }

    std::string generate(Generator& gen, const P1& arg1, const Args&... args) const { 
        return op->accept(gen, {&arg1, &args...}, {});
    }
    
    Function<Args..., R> operator()(const P1& arg1) const requires ConcreteType<P1> {
        return Function<Args..., R>(std::make_shared<Curried<P1>>(this->op, sizeof...(Args), arg1));
    }

    template<typename T>
    auto operator()(const T& arg1) const requires (GenericType<P1>) {
        return typename replacement<P1, T, Function<Args..., R>>::type(
            std::make_shared<Curried<T>>(this->op, sizeof...(Args), arg1)
        );
    }

    template<typename Arg1, typename... Args2>
    auto operator()(const Arg1& arg1, const Args2&... args) const requires (FunjitType<Arg1> && (FunjitType<Args2> && ...))  { 
        return (*this)(arg1)(args...);
    }
};

// Specialization for arbitrary parameters functions with two parameters
template<typename P1, typename... Rest>
requires (FunjitType<P1> && (FunjitType<Rest> && ...))
class Function<P1, Rest...> : 
    public function_bridge<typename Function<Rest...>::return_type, 
    decltype(std::tuple_cat(
        std::declval<std::tuple<P1>>(), 
        std::declval<typename Function<Rest...>::arguments_tuple>()))> {
public:
    using return_type = typename Function<Rest...>::return_type;
    Signature signature() const override { return signature_of<Function>(); }
    using arguments_tuple = decltype(std::tuple_cat(
        std::declval<std::tuple<P1>>(), 
        std::declval<typename Function<Rest...>::arguments_tuple>()));

    std::string type(const GeneticTypeMapping& = {}) const override { return TypeInfo<Function<P1, Rest...>>::name(); }

    using function_bridge<return_type, arguments_tuple>::function_bridge;
};

} // namespace funjit
