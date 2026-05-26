#pragma once

#include <string>
#include <atomic>
#include <vector>
#include "generator.h"

namespace funjit {

/**
 * @brief This class is the superclass of all classes that are going
 * to have a unique identifier. 
 * 
 * In our case, this is going to be used for the FunctionImpl class,
 * so that we can assign a unique identifier to each function implementation.
 * 
 */
class UniqueId {
    static std::atomic<unsigned long> currentId;
protected:
    unsigned long id_;
public:
    UniqueId() : id_(currentId++) {}
    unsigned long id() const { return id_; }
};

inline std::atomic<unsigned long> UniqueId::currentId = {0};

/**
 * @brief This represents anything that can be directly generated into expressions
 * and code.
 * 
 */
class Generable {
public:
    virtual ~Generable() = default;
    virtual std::string generate(Generator& gen) const = 0;
};

/**
 * @brief This is the implementation class for the Function template.
 * 
 * This class contains the actual implementation details for a function in our JIT compiler.
 * It follows a PIMPL pattern, so the user only interacts with the Function class,
 * which holds a pointer to an instance of this class.
 * 
 * Note that this class should never be used directly for inheritance.
 * The generate method here includes the return type in the paramter pack
 * so below we have specializations for different numbers of parameters.
 * 
 * @tparam T The parameter pack of a function. The rightmost type is the
 * return type, and the rest are the parameter types.
 */
template<typename Result, typename ... Args>
class FunctionImpl : public UniqueId {

public:
//    FunctionImpl() { std::cout << "Constructing " << this->id() << std::endl; }
    virtual ~FunctionImpl() = default;
    
    // Maybe we need to avoid implementing this for the general case
    virtual std::string generate(Generator& gen, const Args&... args) const = 0;
 
};

// Specialization for functions with zero parameters
template<typename R>
class FunctionImpl<R> : public UniqueId, public Generable {
public:
//    FunctionImpl() { std::cout << "Constructing " << this->id() << std::endl; }
    virtual ~FunctionImpl() = default;

    //This comes from the parent generable interface so we comment it
    // virtual std::string generate(Generator& gen) const = 0;
    
    // This is used for the case where whatever value, it 
    //  is so simple that doesn't need to be cached in a variable to avoid
    //  being recalculated. For instance, a constant or a symbol are always simple,
    //  but any other operation is not.
    virtual bool is_simple() const { return false; }
};


template<typename R, typename P1, typename P2>
class BinaryOp : public FunctionImpl<R, P1, P2> {
    std::string op;
public:
    BinaryOp(const std::string& operation) : op(operation) {}
    virtual ~BinaryOp() = default;
    virtual std::string generate(Generator& gen, const P1& arg1, const P2& arg2) const override {
        return "(" + arg1.generate(gen) + " " + op + " " + arg2.generate(gen) + ")";
    }
};

template<typename R, typename... Args>
class PrimitiveFunction : public FunctionImpl<R, Args...> {
    std::string name;
public:
    PrimitiveFunction(const std::string& functionName) : name(functionName) {}
    virtual ~PrimitiveFunction() = default;
    virtual std::string generate(Generator& gen, const Args&... args) const override {
        std::string result = name + "(";
        ((result += args.generate(gen) + ", "), ...);
        if constexpr (sizeof...(Args) > 0) {
            result.pop_back(); // Remove the last space
            result.pop_back(); // Remove the last comma
        }
        result += ")";
        return result;
    }
};

template<typename F, typename R, typename... Args>
class UserFunction : public FunctionImpl<R, Args...> {
    F func;
public:
    UserFunction(const F& func) : func(func) {}
    UserFunction(F&& func) : func(std::move(func)) {}
    virtual ~UserFunction() = default;
    virtual std::string generate(Generator& gen, const Args&... args) const override {
        return func(args...).generate(gen);
    }
};

} // namespace funjit