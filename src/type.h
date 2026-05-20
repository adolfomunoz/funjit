#pragma once
#include <memory>
#include <string>
#include "function-impl.h"

namespace funjit {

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
    std::string generate() const {  return impl->generate(); }
    virtual std::string generate_type() const = 0;
};

template<typename T, typename Data>
class Constant : public FunctionImpl<T> {
    Data data;
public:
    Constant(const Data& data) : data(data) {}
    Constant(Data&& data) : data(std::move(data)) {}
    virtual ~Constant() = default;
    virtual std::string generate() const {
        return std::to_string(data);
    }
};

} // namespace funjit
