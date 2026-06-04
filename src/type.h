#pragma once
#include <concepts>
#include <memory>
#include <string>
#include <sstream>
#include <iomanip>
#include "op.h"

namespace funjit {

/** 
 * @brief This struct are the type traits that link the funjit type to the 
 * specific C++ native type. Must be specialized at every funjit type.
 */
template<typename T>
struct native {
    using type = void; // Default to void, should be specialized for actual types
    static const char* type_name() { return "void"; } // Default name, should be specialized
};



/**
 * @brief This is a CRTP (Curiously Recurring Template Pattern) base class for all types in our JIT compiler.
 * 
 * @tparam Self 
 */
template<typename Self>
class Type : public Generable {
    std::shared_ptr<Op> op;
    friend class Generic;
public:
    Type(std::shared_ptr<Op> op) : op(op) {}
    const std::shared_ptr<Op>& get_op() const override { return op; }
    std::string type() const override { return native<Self>::type_name(); }
    std::string generate(Generator& gen) const override {
        return op->accept(gen, {});
    }
};



class Symbol : public Generable {
    std::shared_ptr<Op> op;
    
public:
    Symbol(const std::string& name) : op(std::make_shared<Constant>(name)) {}
    virtual ~Symbol() = default;
    virtual std::string generate(Generator& gen) const override {
        return op->accept(gen, {});
    }
    const std::shared_ptr<Op>& get_op() const override { return op; }
};


} // namespace funjit
