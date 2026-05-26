#pragma once

#include "function-impl.h"
#include <concepts>

namespace funjit {
/** 
 * @brief This type is used to mark all generic types through inheritance so that
 * the concept that checks is easier to implement.
 */
class Generic : public Generable {
    const Generable& impl;
public:
    Generic(const Generable& impl) : impl(impl) {}
    std::string generate(Generator& gen) const override {
        return impl.generate(gen);
    }
};

namespace generic {
    class a : public Generic {};
    class b : public Generic {};
    class c : public Generic {};
    class d : public Generic {};
    class e : public Generic {};
    class f : public Generic {};
    class g : public Generic {};
    class h : public Generic {};
    class i : public Generic {};
    class j : public Generic {};
}

/**
 * @brief Concept that verifies a class cleanly and publicly inherits 
 * from the Generic base class so it represents a generic funjit type.
 */
template<typename T>
concept GenericType = std::derived_from<T, Generic>;


} // namespace funjit