#pragma once
#include <memory>
#include "function-impl.h"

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
    std::tuple<Args...> args;
public:
    Solved(Function<Args..., R> func, Args&&... args) : 
            func(func), args(std::forward<Args>(args)...) {}
    virtual std::string generate() const override {
        return func.generate(std::get<Args>(args)...);
    }
};

// Specialization for functions with one parameter
template<typename P, typename R>
class Function<P, R> {
    std::shared_ptr<FunctionImpl<R, P>> impl;
public: 
    Function(std::shared_ptr<FunctionImpl<R, P>> impl) : impl(impl) {}
    std::string generate(P&& arg) const { return impl->generate(std::forward<P>(arg)); }
    R operator()(P&& arg) const { 
        return R(Solved<R, P>(*this, std::forward<P>(arg)));
    }     
};

// Specialization for functions with two parameters
template<typename P1, typename P2, typename R>
class Function<P1, P2, R> {
    std::shared_ptr<FunctionImpl<R, P1, P2>> impl;
public:
    Function(std::shared_ptr<FunctionImpl<R, P1, P2>> impl) : impl(impl) {}
    std::string generate(P1&& arg1, P2&& arg2) const { 
        return impl->generate(std::forward<P1>(arg1), std::forward<P2>(arg2)); 
    }
    R operator()(P1&& arg1, P2&& arg2) const { 
        return R(Solved<R, P1, P2>(*this, std::forward<P1>(arg1), std::forward<P2>(arg2)));
    }
};