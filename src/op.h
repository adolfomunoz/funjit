#pragma once

#include <string>
#include <atomic>
#include <vector>
#include "generator.h"

namespace funjit {

class Op;

/**
 * @brief This represents anything that can be directly generated into expressions
 * and code.
 * 
 */
class Generable {
public:
    virtual ~Generable() = default;
    virtual std::string generate(Generator& gen) const = 0;
    virtual std::string type() const { return "unknown"; }
    virtual std::shared_ptr<Op> get_op() const = 0;
};

/**
 * @brief This is the implementation class for the Function template.
 * 
 * This class contains the actual implementation details for a function in our JIT compiler.
 * It follows a PIMPL pattern, so the user only interacts with the Function class,
 * which holds a pointer to an instance of this class.
 * 
 * Note that this class should never be used directly.
 */
class Op {
    static std::atomic<unsigned long> currentId;
protected:
    unsigned long id_;
public:
    Op() : id_(currentId++) {}
    unsigned long id() const { return id_; }
    virtual ~Op() = default;
    
    virtual std::string generate(Generator& gen, 
        const std::vector<const Generable*>& args = {}) const = 0;
 
    // This is used for the case where whatever value, it 
    //  is so simple that doesn't need to be cached in a variable to avoid
    //  being recalculated. For instance, a constant or a symbol are always simple,
    //  but any other operation is not.
    virtual bool is_simple() const { return false; }
};

inline std::atomic<unsigned long> Op::currentId = {0};

class BinaryOp : public Op {
    std::string op;
public:
    BinaryOp(const std::string& operation) : op(operation) {}
    virtual ~BinaryOp() = default;
    virtual std::string generate(Generator& gen, const std::vector<const Generable*>& args) const override {
        if (args.size() != 2) {
            throw std::invalid_argument("BinaryOp requires exactly two arguments");
        }
        return "(" + args[0]->generate(gen) + " " + op + " " + args[1]->generate(gen) + ")";
    }
};

class PrimitiveFunction : public Op {
    std::string name;
public:
    PrimitiveFunction(const std::string& functionName) : name(functionName) {}
    virtual ~PrimitiveFunction() = default;
    virtual std::string generate(Generator& gen, const std::vector<const Generable*>& args) const override {
        std::string result = name + "(";
        for (const auto& arg : args) {
            result += arg->generate(gen) + ", ";
        }
        if (!args.empty()) {
            result.pop_back(); // Remove the last space
            result.pop_back(); // Remove the last comma
        }
        result += ")";
        return result;
    }
};

template<typename F, typename R, typename... Args>
class UserFunction : public Op {
    F func;
public:
// Helper function that uses a parameter pack expansion (Is...) to unpack the vector
    template<size_t... Is>
    std::string generate_with_tuple(Generator& gen, const std::vector<const Generable*>& args, std::index_sequence<Is...>) const {
        using ArgTuple = std::tuple<Args...>;
        
        // 1. Convert each raw Generable* back into its respective frontend type
        // 2. Pass them all as distinct arguments into the lambda
        return func(
            *static_cast<const typename std::tuple_element<Is, ArgTuple>::type*>(args[Is])...
        ).generate(gen);
    }

public:
    UserFunction(const F& func) : func(func) {}
    UserFunction(F&& func) : func(std::move(func)) {}
    virtual ~UserFunction() = default;

    virtual std::string generate(Generator& gen, const std::vector<const Generable*>& args) const override {
        // Create an index sequence matching the number of arguments (e.g., 0, 1, 2...)
        return generate_with_tuple(gen, args, std::make_index_sequence<sizeof...(Args)>{});
    }
};

template<typename P1>
class Curried : public Op {
    std::shared_ptr<Op> func;
    unsigned int num_args;
    P1 arg1;
public:
    Curried(std::shared_ptr<Op> func, unsigned int num_args, const P1& arg1) : 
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

} // namespace funjit