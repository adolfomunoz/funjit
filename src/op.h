#pragma once

#include <string>
#include <atomic>
#include <vector>
#include <list>
#include <tuple>
#include <map>
#include <algorithm>
#include <iostream>
#include "generator.h"

namespace funjit {

class Op;

struct Signature {
    std::string name;
    std::vector<Signature> parameters;
    std::string result;
};

/**
 * @brief This represents anything that can be directly generated into expressions
 * and code.
 * 
 */
class Generable {
public:
    virtual ~Generable() = default;
    virtual std::string generate(Generator& gen, const GeneticTypeMapping& mapping) const = 0;
    virtual std::string type(const GeneticTypeMapping& = {}) const { return "unknown"; }
    virtual Signature signature() const { return {type(), {}, type()}; }
    virtual const std::shared_ptr<Op>& get_op() const = 0;
};

/** @brief This is the implementation class for the Function template.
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
    
    virtual std::string accept(Generator& gen, 
        const std::vector<const Generable*>& args, const GeneticTypeMapping& mapping) const = 0;
 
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
    const std::string& operation() const { return op; }
    virtual std::string accept(Generator& gen, const std::vector<const Generable*>& args, const GeneticTypeMapping& mapping) const override {
        if (args.size() != 2) {
            throw std::invalid_argument("BinaryOp requires exactly two arguments");
        }
        return gen.visit(*this, args, mapping);
    }
};

class PrimitiveFunction : public Op {
    std::string name;
public:
    PrimitiveFunction(const std::string& functionName) : name(functionName) {}
    virtual ~PrimitiveFunction() = default;
        const std::string& function_name() const { return name; }
    virtual std::string accept(Generator& gen, const std::vector<const Generable*>& args, const GeneticTypeMapping& mapping) const override {
        return gen.visit(*this, args, mapping);
    }
};

class Constant : public Op {
    std::string value_; // Also works with symbols
public:
    Constant(const std::string& val) : value_(val) {}
    virtual ~Constant() = default;
    const std::string& value() const { return value_; }
    std::string accept(Generator& gen, const std::vector<const Generable*>& args, const GeneticTypeMapping& mapping) const override{
        if (!args.empty()) {
            throw std::invalid_argument("Constant does not accept any arguments");
        }
        return gen.visit(*this, args, mapping);
    }
    bool is_simple() const override { return true; }
};



} // namespace funjit
