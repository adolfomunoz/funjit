#pragma once

#include <string>

/**
 * @brief This class is the superclass of all classes that are going
 * to have a unique identifier. 
 * 
 * In our case, this is going to be used for the FunctionImpl class,
 * so that we can assign a unique identifier to each function implementation.
 * 
 */
class UniqueId {
    static unsigned long currentId;
protected:
    unsigned long id_;
public:
    UniqueId() : id_(currentId++) {}
    unsigned long id() const { return id_; }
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
    virtual ~FunctionImpl() = default;
    
    // Maybe we need to avoid implementing this for the general case
    virtual std::string generate(Args&&... args) const = 0;
};

// Specialization for functions with zero parameters
template<typename R>
class FunctionImpl<R> : public UniqueId {
public:
    virtual ~FunctionImpl() = default;

    virtual std::string generate() const = 0;
};


template<typename P1, typename P2, typename R>
class BinaryOp : public FunctionImpl<P1, P2, R> {
    std::string op;
public:
    BinaryOp(const std::string& operation) : op(operation) {}
    virtual ~BinaryOp() = default;
    virtual std::string generate(P1&& arg1, P2&& arg2) const override {
        return "(" + arg1.generate() + " " + op + " " + arg2.generate() + ")";
    }
};
