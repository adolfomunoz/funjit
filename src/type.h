#pragma once
#include <memory>
#include <string>
#include <sstream>
#include <iomanip>
#include "function-impl.h"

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
class Type {
    std::shared_ptr<FunctionImpl<Self>> impl;
public:
    Type(std::shared_ptr<FunctionImpl<Self>> impl) : impl(impl) {}
    std::string generate(Generator& gen) const {
        if ((!impl->is_simple()) && (impl.use_count() > 1)) {
            gen.assignment(native<Self>::type_name(), "v_" + std::to_string(impl->id()), impl->generate(gen));
            return "v_" + std::to_string(impl->id());
        } else {
            return impl->generate(gen);
        } 
    }

    /**
     * @brief This function is not meant to be called directly by users. 
     * It can be used to double check the generated code.
     * 
     * @param gen 
     * @return std::string 
     */
    std::string jit_code(Generator& gen) const {
        gen.code(native<Self>::type_name(), "jit_func", impl->generate(gen));
    }
};

template<typename T, typename Data>
class Constant : public FunctionImpl<T> {
    Data data;
public:
    Constant(const Data& data) : data(data) {}
    Constant(Data&& data) : data(std::move(data)) {}
    virtual ~Constant() = default;
    virtual std::string generate(Generator& gen) const {
        if constexpr (std::is_same_v<Data, bool>) {
            return data ? "true" : "false";
        } else if constexpr (std::is_floating_point_v<Data>) {
            std::ostringstream ss;
            ss << std::scientific << std::setprecision(16) << data;
            return ss.str();
        } else {
            return std::to_string(data);
        }
    }
    bool is_simple() const override { return true; }
};

/**
template<typename T>
class Symbol : public FunctionImpl<T> {
    std::string name;
public:
    Symbol(const std::string& name) : name(name) {}
    virtual ~Symbol() = default;
    virtual std::string generate(Generator& gen) const {
        return name;
    }
    bool is_simple() const override { return true; }
};
**/


} // namespace funjit
