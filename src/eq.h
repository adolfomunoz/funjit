#pragma once

#include "bool.h"
#include "generic.h"
#include "function.h"
#include <concepts>

namespace funjit {

/** Eq is a typeclass for types that support equality comparison, inspired by Haskell's Eq typeclass */
/** Typeclasses are defined as CRTPs with all operators defined
 * - First we define a concept that captures the required operations and properties for the 
 * typeclass. 
 * - Then we define a class template that inherits from Generic, which serves as a wrapper for the 
 * typeclass. This class can be instantiated with any type that satisfies the concept, 
 * and it provides a way to check at compile time if a type is a Num.
 * - The satisfies member is a constexpr boolean that checks if a given type U satisfies the 
 * concept.
 * - We then define a CRTP for instances of the typeclass, which allows us to define 
 * defalt behavior of operators and methods.
 */

/** CRTP for Eq instances */
template<typename T>
class InstanceEq {
public:
    Bool operator==(const T& that) const {
        return !(static_cast<const T&>(*this) != that);
    }
    Bool operator!=(const T& that) const {
        return !(static_cast<const T&>(*this) == that);
    }
};

/** We first define the concept for Eqs */
template<typename T>
concept ConceptEq = FunjitType<T> && std::derived_from<T, InstanceEq<T>>;

/** Typeclass wrapper, a Generic placeholder */
template<typename T>
requires GenericType<T>
class Eq : public Generic {
public:
    using Generic::Generic; // Inherit constructors
    static std::string generic_name() { return T::generic_name(); }
    std::string variable_name() const override { return generic_name(); }

    // Concept check for Eq. Every typeclass defined like this should have this "satisfies" member to allow compile-time checks.
    template<typename U>
    static constexpr bool satisfies = ConceptEq<U>;

public:
    Bool operator==(const Eq<T>& that) const; 
};

template<typename T>
requires GenericType<T>
inline Function<Eq<T>, Eq<T>, Bool> _eq_eq_(
    std::make_shared<BinaryOp>("=="));

template<typename T>
requires GenericType<T>
inline Bool Eq<T>::operator==(const Eq<T>& that) const {
    return _eq_eq_<T>(*this, that);
}

} // namespace funjit