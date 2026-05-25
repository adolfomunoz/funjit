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

template<typename R, typename ... Args>
class Solved<R, std::tuple<Args...>> : public FunctionImpl<R> {
    Function<Args..., R> func;
    std::tuple<std::decay_t<Args>...> args;
public:
    Solved(Function<Args..., R> func, const std::tuple<Args...>& args) : 
            func(func), args(args) {}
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
};


// Specialization for functions with two parameters
template<typename P1, typename P2, typename R>
class Function<P1, P2, R> {
    std::shared_ptr<FunctionImpl<R, P1, P2>> impl;
public:
    using return_type = R;
    using arguments_tuple = std::tuple<P1, P2>;

    template<typename F>
    requires std::is_invocable_r_v<R, F, P1, P2> && 
        (!std::is_same_v<std::decay_t<F>, Function<P1, P2, R>>)
    Function(F&& func) :
        impl(std::make_shared<UserFunction<std::decay_t<F>, R, P1, P2>>(std::forward<F>(func))) {}

    Function(std::shared_ptr<FunctionImpl<R, P1, P2>> impl) : 
        impl(impl) {}

    Function(const Function<P1, P2, R>& that) : 
        impl(that.impl) {}

    std::string generate(Generator& gen, const P1& arg1, const P2& arg2) const { 
        return impl->generate(gen, arg1, arg2); 
    }
    R operator()(const P1& arg1, const P2& arg2) const { 
        return R(std::make_shared<Solved<R, P1, P2>>(*this, arg1, arg2));
    }
};


template<typename R, typename T>
struct function_bridge {};

template<typename R, typename... Args>
struct function_bridge<R, std::tuple<Args...>> {
protected:
    std::shared_ptr<FunctionImpl<R, Args...>> impl;
public:
    template<typename F>
    requires (std::is_invocable_r_v<R, F, Args...> && 
    (!std::is_same_v<std::decay_t<F>, Function<Args..., R>>))
    function_bridge(F&& func) :
        impl(std::make_shared<UserFunction<std::decay_t<F>, R, Args...>>(std::forward<F>(func))) {}
    
        function_bridge(std::shared_ptr<FunctionImpl<R, Args...>> impl) : 
        impl(impl) {}

    function_bridge(const function_bridge<R, std::tuple<Args...>>& that) : 
        impl(that.impl) {}

    std::string generate(Generator& gen, const Args&... args) const { 
        return impl->generate(gen, args...); 
    }
    R operator()(const Args&... args) const { 
        return R(std::make_shared<Solved<R, Args...>>(*this, args...));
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