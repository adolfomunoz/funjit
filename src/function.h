#pragma once
#include <memory>
#include <functional>
#include <tuple>
#include <type_traits>
#include <concepts>
#include "function-impl.h"
#include "type.h"
#include "generic.h"

namespace funjit {


/**
 * @brief This is going to represent a function in our JIT compiler. 
 * 
 * This is what the user sees. However, this follows a PIMPL pattern, 
 * so the actual implementation is hidden in FunctionImpl. 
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
    std::shared_ptr<FunctionImpl> impl;
public:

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

template<typename P1>
class Curried : public FunctionImpl {
    std::shared_ptr<FunctionImpl> func;
    unsigned int num_args;
    P1 arg1;
public:
    Curried(std::shared_ptr<FunctionImpl> func, unsigned int num_args, const P1& arg1) : 
            func(func), num_args(num_args), arg1(arg1) {}

    virtual std::string generate(Generator& gen, const std::vector<const Generable*>& args) const override {
        if (args.size() != num_args) {
            throw std::invalid_argument("Expected " + std::to_string(num_args) + " arguments, but got " + std::to_string(args.size()));
        }
        std::vector<const Generable*> new_args = {&arg1};
        new_args.insert(new_args.end(), args.begin(), args.end());
        return func->generate(gen, new_args);
    }
};


template<typename From, typename To, typename T>
requires (GenericType<From>)
struct replacement {
    using type = T; // Default to T, should be specialized for actual replacements
};

//I have realized that I need to transform generics into generics as well so I remove the r
// requirement of ConcreteType<To> in the next specializations
template<typename From, typename To>
requires (GenericType<From> && (!isGenericFunction<From>::value))
struct replacement<From, To, From> {
    using type = To; // Replace From with To
};

template<typename From, typename To, typename... Args>
requires (GenericType<From> && (!isGenericFunction<From>::value))
struct replacement<From, To, Function<Args...>> {
    using type = Function<typename replacement<From, To, Args>::type...>;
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

// Specialization for functions with one parameter
template<typename P, typename R>
requires (FunjitType<P> && FunjitType<R>)
class Function<P, R> : public Generable {
    std::shared_ptr<FunctionImpl> impl;
public:
    using return_type = R;
    using arguments_tuple = std::tuple<P>;

    std::shared_ptr<FunctionImpl> get_impl() const { return impl; }

    template<typename F>
    requires 
//        ((ConcreteType<Function> && std::is_invocable_r_v<R, F, P>) || 
//        GenericType<Function>)    && (!is_function<std::decay_t<F>>::value)
        std::is_invocable_r_v<R, F, P> && (!is_function<std::decay_t<F>>::value)
    Function(F&& func) :
        impl(std::make_shared<UserFunction<std::decay_t<F>, R, P>>(std::forward<F>(func))) {}

    Function(std::shared_ptr<FunctionImpl> impl) : 
        impl(impl) {}

    Function(const Function<P,R>& that) : 
        impl(that.impl) {}

    std::string generate(Generator& gen) const override {
        throw std::logic_error("Cannot generate a bare function value without arguments");
    }

    std::string generate(Generator& gen, const P& arg) const { return impl->generate(gen, arg); }
    
    R operator()(const P& arg) const requires (ConcreteType<P>){ 
        return R(std::make_shared<Curried<P>>(impl, 0, arg));
    }

    template<typename T>
    typename replacement<P, T, R>::type operator()(const T& arg) const requires (GenericType<P>) {
        return typename replacement<P, T, R>::type(
            std::make_shared< Curried<T> >(impl, 0, arg)
        );
    }
    
    template<typename Q>
    Function<Q, R> operator*(Function<Q, P> next) const requires (ConcreteType<P>) {
        return [*this, next](const Q& arg) {
            return (*this)(next(arg));
        };
    }
};



template<typename R, typename P1, typename... Args>
struct function_bridge<R, std::tuple<P1, Args...>> : public Generable {
protected:
    std::shared_ptr<FunctionImpl> impl;
public:
    std::shared_ptr<FunctionImpl> get_impl() const { return impl; }

    template<typename F>
    requires 
//        ((ConcreteType<Function> && std::is_invocable_r_v<R, F, P1, Args...>)
//        || GenericType<Function>) && (!is_function<std::decay_t<F>>::value)
        std::is_invocable_r_v<R, F, P1, Args...> && (!is_function<std::decay_t<F>>::value)

    function_bridge(F&& func) :
        impl(std::make_shared<UserFunction<std::decay_t<F>, R, P1, Args...>>(std::forward<F>(func))) {}
    
        function_bridge(std::shared_ptr<FunctionImpl> impl) : 
        impl(impl) {}

    function_bridge(const function_bridge<R, std::tuple<P1, Args...>>& that) : 
        impl(that.impl) {}

    std::string generate(Generator& gen) const override {
        throw std::logic_error("Cannot generate a bare function value without arguments");
    }

    std::string generate(Generator& gen, const P1& arg1, const Args&... args) const { 
        return impl->generate(gen, arg1, args...); 
    }
    
    Function<Args..., R> operator()(const P1& arg1) const requires ConcreteType<P1> {
        return Function<Args..., R>(std::make_shared<Curried<P1>>(this->impl, sizeof...(Args), arg1));
    }

    template<typename T>
    auto operator()(const T& arg1) const requires (GenericType<P1>) {
        return typename replacement<P1, T, Function<Args..., R>>::type(
            std::make_shared<Curried<T>>(this->impl, sizeof...(Args), arg1)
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
    using arguments_tuple = decltype(std::tuple_cat(
        std::declval<std::tuple<P1>>(), 
        std::declval<typename Function<Rest...>::arguments_tuple>()));

    using function_bridge<return_type, arguments_tuple>::function_bridge;
};

} // namespace funjit