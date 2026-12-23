#pragma once
#include <concepts>
#include <memory>
#include <string>
#include <sstream>
#include <iomanip>
#include "op.h"
#include "typeinfo-fwd.h"

namespace funjit {

// Forward declaration so Type<Self> can provide operator!= without including bool.h
class Bool;

/** 
 * @brief This struct are the type traits that link the funjit type to the 
 * specific C++ native type. Must be specialized at every funjit type.
 */
template<typename T>
struct native;



/**
 * @brief This is a CRTP (Curiously Recurring Template Pattern) base class for all types in our JIT compiler.
 * 
 * @tparam Self 
 */
template<typename Self>
class Type : public Generable {
    const std::shared_ptr<Op> op;
    friend class Generic;
public:
    Type(std::shared_ptr<Op> op) : op(op) {}
    Type(const Type&) = default;
    Type& operator=(const Type&) = delete;
    const std::shared_ptr<Op>& get_op() const override { return op; }
    std::string type(const GeneticTypeMapping& = {}) const override { return TypeInfo<Self>::name(); }
    std::string generate(Generator& gen, const GeneticTypeMapping& mapping) const override {
        return op->accept(gen, {}, mapping);
    }
};



class Symbol : public Generable {
    std::string type_name;
    std::shared_ptr<Op> op;
    
public:
    Symbol(const std::string& name, const std::string& type_name)
        : type_name(type_name), op(std::make_shared<Constant>(name)) {}
    Symbol(const std::string& name, const Signature& signature)
        : type_name(signature.name) {
        if (signature.parameters.empty()) op = std::make_shared<Constant>(name);
        else op = std::make_shared<PrimitiveFunction>(name);
    }
    std::string type(const GeneticTypeMapping& = {}) const override { return type_name; }
    virtual ~Symbol() = default;
    virtual std::string generate(Generator& gen, const GeneticTypeMapping& mapping) const override {
        return op->accept(gen, {}, mapping);
    }
    const std::shared_ptr<Op>& get_op() const override { return op; }
};


} // namespace funjit
