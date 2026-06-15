#pragma once

#include "generic.h"
#include "function.h"
#include "ord.h"
#include <concepts>

namespace funjit {

/** Num is a typeclass for numeric types, inspired by Haskell's Num typeclass */
/** Typeclasses are defined as CRTPs with all operators defined
 * - First we define a concept that captures the required operations and properties for the 
 * typeclass. 
 * - Then we define a class template that inherits from Generic, which serves as a wrapper for the 
 * typeclass. This class can be instantiated with any type that satisfies the concept, 
 * and it provides a way to check at compile time if a type is a Num.
 * - The satisfies member is a constexpr boolean that checks if a given type U satisfies the 
 * concept.
 * - We then define a CRTP for instances of the typeclass, which allows us to define 
 * default behavior of operators and methods.
 */

/** We first define the concept for Nums */
template<typename T>
concept ConceptNum = FunjitType<T> && requires(T a, T b) {
    { a + b } -> std::same_as<T>;
    { a - b } -> std::same_as<T>;
    { a * b } -> std::same_as<T>;
    {  -a  } -> std::same_as<T>;
};

/** CRTP for Num instances.
 * Concrete types must define all three arithmetic operators directly;
 * there is no single primitive to derive the others from.
 */
template<typename T>
class InstanceNum {
};

/** Typeclass wrapper, a Generic placeholder */
template<typename T>
requires GenericType<T>
class Num : public Generic, public InstanceNum<Num<T>> {
public:
    using Generic::Generic; // Inherit constructors
    static std::string generic_name() { return T::generic_name(); }

    // Concept check for Num. Every typeclass defined like this should have this "satisfies" member to allow compile-time checks.
    template<typename U>
    static constexpr bool satisfies = ConceptNum<U>;

    Num<T> operator+(const Num<T>& that) const;
    Num<T> operator-(const Num<T>& that) const;
    Num<T> operator*(const Num<T>& that) const;
    Num<T> operator-() const;
};

template<typename T>
requires GenericType<T>
inline Function<Num<T>, Num<T>, Num<T>> _num_plus_(
    std::make_shared<BinaryOp>("+"));

template<typename T>
requires GenericType<T>
inline Num<T> Num<T>::operator+(const Num<T>& that) const {
    return _num_plus_<T>(*this, that);
}

template<typename T>
requires GenericType<T>
inline Function<Num<T>, Num<T>, Num<T>> _num_minus_(
    std::make_shared<BinaryOp>("-"));

template<typename T>
requires GenericType<T>
inline Num<T> Num<T>::operator-(const Num<T>& that) const {
    return _num_minus_<T>(*this, that);
}

template<typename T>
requires GenericType<T>
inline Function<Num<T>, Num<T>, Num<T>> _num_mul_(
    std::make_shared<BinaryOp>("*"));

template<typename T>
requires GenericType<T>
inline Num<T> Num<T>::operator*(const Num<T>& that) const {
    return _num_mul_<T>(*this, that);
}

template<typename T>
requires GenericType<T>
inline Function<Num<T>, Num<T>> _num_negate_(
    std::make_shared<PrimitiveFunction>("-"));

template<typename T>
requires GenericType<T>
inline Num<T> Num<T>::operator-() const {
    return _num_negate_<T>(*this);
}

Function<Num<generic::a>, Num<generic::a>> negate =
    [] (const auto& x) { return -x; };

Function<Num<generic::a>, Num<generic::a>, Num<generic::a>> substract =
    [] (const auto& a, const auto& b) { return b - a; };

}   // namespace funjit