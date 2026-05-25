#pragma once
#include <memory>
#include <functional>
#include <tuple>
#include <type_traits>
#include "function-impl.h"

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
    std::shared_ptr<FunctionImpl<T...>> impl;
public:

};

// Specialization for functions with zero parameters are types.

template<typename R, typename ... Args>
class Solved : public FunctionImpl<R> {
    Function<Args..., R> func;
    std::tuple<std::decay_t<Args>...> args;
public:
    Solved(Function<Args..., R> func, const Args&... args) : 
            func(func), args(args...) {}
    virtual std::string generate(Generator& gen) const override {
        return std::apply([&](const auto&... unpacked){ return func.generate(gen, unpacked...); }, args);
    }
};

// Specialization for functions with one parameter
template<typename P, typename R>
class Function<P, R> {
    std::shared_ptr<FunctionImpl<R, P>> impl;
public:
    using return_type = R;
    using arguments_tuple = std::tuple<P>;

    template<typename F>
    requires std::is_invocable_r_v<R, F, P> && 
        (!std::is_same_v<std::decay_t<F>, Function<P, R>>)
    Function(F&& func) :
        impl(std::make_shared<UserFunction<std::decay_t<F>, R, P>>(std::forward<F>(func))) {}

    Function(std::shared_ptr<FunctionImpl<R, P>> impl) : 
        impl(impl) {}

    Function(const Function<P,R>& that) : 
        impl(that.impl) {}

    std::string generate(Generator& gen, const P& arg) const { return impl->generate(gen, arg); }
    R operator()(const P& arg) const { 
        return R(std::make_shared<Solved<R, P>>(*this, arg));
    }
    
    template<typename Q>
    Function<Q, R> operator*(Function<Q, P> next) const {
        return [*this, next](const Q& arg) {
            return (*this)(next(arg));
        };
    }
};


template<typename R, typename T>
struct function_bridge {};

template<typename R, typename P1, typename ... Args>
class Curried : public FunctionImpl<R, Args...> {
    Function<P1,Args..., R> func;
    P1 arg1;
public:
    Curried(Function<P1,Args..., R> func, const P1& arg1) : 
            func(func), arg1(arg1) {}

    virtual std::string generate(Generator& gen, const Args&... args) const override {
        return func.generate(gen, arg1, args...);
    }

};

template<typename R, typename P1, typename... Args>
struct function_bridge<R, std::tuple<P1, Args...>> {
protected:
    std::shared_ptr<FunctionImpl<R, P1,Args...>> impl;
public:
    template<typename F>
    requires (std::is_invocable_r_v<R, F, P1, Args...> && 
    (!std::is_same_v<std::decay_t<F>, Function<P1, Args..., R>>) &&
    (!std::is_same_v<std::decay_t<F>, function_bridge<R, std::tuple<P1, Args...>>>))
    function_bridge(F&& func) :
        impl(std::make_shared<UserFunction<std::decay_t<F>, R, P1, Args...>>(std::forward<F>(func))) {}
    
        function_bridge(std::shared_ptr<FunctionImpl<R, P1, Args...>> impl) : 
        impl(impl) {}

    function_bridge(const function_bridge<R, std::tuple<P1, Args...>>& that) : 
        impl(that.impl) {}

    std::string generate(Generator& gen, const P1& arg1, const Args&... args) const { 
        return impl->generate(gen, arg1, args...); 
    }
    
    R operator()(const P1& arg1, const Args&... args) const { 
        return R(std::make_shared<Solved<R, P1, Args...>>(Function<P1, Args..., R>(this->impl), arg1, args...));
    }

    Function<Args..., R> operator()(const P1& arg1) const {
        return Function<Args..., R>(std::make_shared<Curried<R, P1, Args...>>(Function<P1, Args..., R>(this->impl), arg1));
    }
};

// Specialization for arbitrary parameters functions with two parameters
template<typename P1, typename... Rest>
class Function<P1, Rest...> : 
    public function_bridge<typename Function<Rest...>::return_type, 
    decltype(std::tuple_cat(
        std::declval<std::tuple<P1>>(), 
        std::declval<typename Function<Rest...>::arguments_tuple>()))> {
public:
    using return_type = typename Function<Rest...>::return_type;
    using args_tuple = decltype(std::tuple_cat(
        std::declval<std::tuple<P1>>(), 
        std::declval<typename Function<Rest...>::arguments_tuple>()));

    using function_bridge<return_type, args_tuple>::function_bridge;
};

} // namespace funjit