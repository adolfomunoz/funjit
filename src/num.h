#pragma once

#include "generic.h"
#include "function.h"
#include <concepts>

namespace funjit {

/** Num is a typeclass for numeric types, inspired by Haskell's Num typeclass */

/** Typeclasses are defined as follows:
 * - First we define a concept that captures the required operations and properties for the 
 * typeclass. 
 * - Then we define a class template that inherits from Generic, which serves as a wrapper for the 
 * typeclass. This class can be instantiated with any type that satisfies the concept, 
 * and it provides a way to check at compile time if a type is a Num.
 * - The satisfies member is a constexpr boolean that checks if a given type U satisfies the 
 * concept.
 */

/** We first define the concept for Nums */
template<typename T>
concept ConceptNum = FunjitType<T> && requires(T a, T b) {
    { a + b } -> std::same_as<T>;
    { a - b } -> std::same_as<T>;
    { a * b } -> std::same_as<T>;
};

/** Typeclass wrapper, a Generic placeholder */
template<typename T>
requires GenericType<T>
class Num : public Generic {
public:
    using Generic::Generic; // Inherit constructors

    // Concept check for Num. Every typeclass defined like this should have this "satisfies" member to allow compile-time checks.
    template<typename U>
    static constexpr bool satisfies = ConceptNum<U>;
};

Function<Num<generic::a>, Num<generic::a>, Num<generic::a>> _gen_plus_(
    std::make_shared<BinaryOp>("+")
);

Function<Num<generic::a>, Num<generic::a>, Num<generic::a>> _gen_minus_(
    std::make_shared<BinaryOp>("-")
);

Function<Num<generic::a>, Num<generic::a>, Num<generic::a>> _gen_mul_(
    std::make_shared<BinaryOp>("*")
);

// Define math operators specifically for the Num class template
template<typename T>
inline Num<T> operator+(const Num<T>& a, const Num<T>& b) {
    return _gen_plus_(a, b);
}

// Define math operators specifically for the Num class template
template<typename T>
inline Num<T> operator-(const Num<T>& a, const Num<T>& b) {
    return _gen_minus_(a, b);
}

template<typename T>
inline Num<T> operator*(const Num<T>& a, const Num<T>& b) {
    return _gen_mul_(a, b);
}

Function<Num<generic::a>, Num<generic::a>, Num<generic::a>> substract = [](const auto& a, const auto& b) { return b - a; };

}   // namespace funjit