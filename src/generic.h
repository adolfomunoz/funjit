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
    Generic(std::shared_ptr<FunctionImpl> impl) : impl(impl) {} 
    std::shared_ptr<FunctionImpl> get_impl() const override { return impl; } 

    std::string generate(Generator& gen) const override {
        return impl->generate(gen);
    }
};

#define GENERIC_TYPE(name) \
    class name : public Generic { \
    public: \
        using funjit::Generic::Generic; \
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




} // namespace funjit