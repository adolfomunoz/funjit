#pragma once

#include "function-impl.h"
#include <concepts>

namespace funjit {
/** 
 * @brief This type is used to mark all generic types through inheritance so that
 * the concept that checks is easier to implement.
 */
class Generic : public Generable {
    std::shared_ptr<FunctionImpl> impl;
public:
    template<typename T>
    Generic(const Type<T>& t) : impl(t.impl) {}
    std::string generate(Generator& gen) const override {
        return impl->generate(gen);
    }
};

#define GENERIC_TYPE(name) \
    class name : public Generic { \
    public: \
        template<typename T> \
        name(const Type<T>& t) : Generic(t) {} \
        static std::string generic_name() { return #name; } \
    };
    

namespace generic {
    GENERIC_TYPE(a)
    GENERIC_TYPE(b)
    GENERIC_TYPE(c)
    GENERIC_TYPE(d)
    GENERIC_TYPE(e)
    GENERIC_TYPE(f)
    GENERIC_TYPE(g)
    GENERIC_TYPE(h)
    GENERIC_TYPE(i)
    GENERIC_TYPE(j)
}

/**
 * @brief Concept that verifies a class cleanly and publicly inherits 
 * from the Generic base class so it represents a generic funjit type.
 */
template<typename T>
concept GenericType = std::derived_from<T, Generic>;



} // namespace funjit