#pragma once

#include <concepts>

namespace funjit {
/** 
 * @brief This type is used to mark all generic types through inheritance so that
 * the concept that checks is easier to implement.
 */
struct Generic {};

namespace generic {
    class A : public Generic {} a;
    class B : public Generic {} b;
    class C : public Generic {} c;
    class D : public Generic {} d;
    class E : public Generic {} e;
    class F : public Generic {} f;
    class G : public Generic {} g;
    class H : public Generic {} h;
    class I : public Generic {} i;
    class J : public Generic {} j;
}

/**
 * @brief Concept that verifies a class cleanly and publicly inherits 
 * from the Generic base class so it represents a generic funjit type.
 */
template<typename T>
concept GenericType = std::derived_from<T, Generic>;


} // namespace funjit