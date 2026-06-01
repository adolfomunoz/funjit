#pragma once
#include <concepts>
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
class Type : public Generable {
    std::shared_ptr<FunctionImpl> impl;
    friend class Generic;
public:
    Type(std::shared_ptr<FunctionImpl> impl) : impl(impl) {}
    std::shared_ptr<FunctionImpl> get_impl() const override { return impl; }
    std::string type() const override { return native<Self>::type_name(); }
    std::string generate(Generator& gen) const override {
        if ((!impl->is_simple()) && (impl.use_count() > 1)) {
            gen.assignment(type(), "v_" + std::to_string(impl->id()), impl->generate(gen));
            return "v_" + std::to_string(impl->id());
        } else {
            return impl->generate(gen);
        } 
    }
};

template<typename Data>
class Constant : public FunctionImpl {
    Data data;
public:
    Constant(const Data& data) : data(data) {}
    Constant(Data&& data) : data(std::move(data)) {}
    virtual ~Constant() = default;
    virtual std::string generate(Generator& gen, const std::vector<const Generable*>& args = {}) const override{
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


class Symbol : public Generable {
    class Impl : public FunctionImpl {
        std::string name;
    public:        Impl(const std::string& name) : name(name) {}
        virtual ~Impl() = default;
        virtual std::string generate(Generator& gen, const std::vector<const Generable*>& args = {}) const override {
            return name;
        }
        bool is_simple() const override { return true; }
    };

    std::shared_ptr<Impl> impl;
    
public:
    Symbol(const std::string& name) : impl(std::make_shared<Impl>(name)) {}
    virtual ~Symbol() = default;
    virtual std::string generate(Generator& gen) const override {
        return impl->generate(gen);
    }
    std::shared_ptr<FunctionImpl> get_impl() const override { return impl; }
};


} // namespace funjit
