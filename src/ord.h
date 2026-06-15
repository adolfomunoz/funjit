#pragma once

#include "bool.h"
#include "generic.h"
#include "function.h"
#include "eq.h"
#include "ifthenelse.h"
#include <concepts>

namespace funjit {

/** Ord is a typeclass for types that support ordering, inspired by Haskell's Ord typeclass */
/** It assumes Eq (i.e., ConceptOrd requires ConceptEq), and adds the four comparison operators.
 * As in Haskell, only '<' needs to be defined by instances; the rest are derived.
 */

/** Concept for Ord — requires Eq plus all four comparison operators */
template<typename T>
concept ConceptOrd = ConceptEq<T> && requires(T a, T b) {
    { a <  b } -> std::same_as<Bool>;
    { a >  b } -> std::same_as<Bool>;
    { a <= b } -> std::same_as<Bool>;
    { a >= b } -> std::same_as<Bool>;
};


/** CRTP for Ord instances.
 * Does not inherit from InstanceEq<T>, it must be inherited directly in the class.
 * Concrete types must define 'operator<'; all other comparison operators are derived here.
 */
template<typename T>
class InstanceOrd  {
public:
    Bool operator<(const T& that) const {
        return that > static_cast<const T&>(*this);
    }
    Bool operator>(const T& that) const {
        return that < static_cast<const T&>(*this);
    }
    Bool operator<=(const T& that) const {
        return !(static_cast<const T&>(*this) > that);
    }
    Bool operator>=(const T& that) const {
        return !(static_cast<const T&>(*this) < that);
    }
};

/** Typeclass wrapper, a Generic placeholder. Eq<T> inherits also from generic */
template<typename T>
requires GenericType<T>
class Ord : public Generic, public InstanceEq<Ord<T>>, public InstanceOrd<Ord<T>> {
public:
    using Generic::Generic; // Inherit constructors
    static std::string generic_name() { return T::generic_name(); }

    // Concept check for Ord.
    template<typename U>
    static constexpr bool satisfies = ConceptOrd<U>;
    
    Bool operator==(const Ord<T>& that) const; 
    Bool operator<(const Ord<T>& that) const;
};

template<typename T>
requires GenericType<T>
inline Function<Ord<T>, Ord<T>, Bool> _ord_lt_(
    std::make_shared<BinaryOp>("<"));

template<typename T>
requires GenericType<T>
inline Bool Ord<T>::operator<(const Ord<T>& that) const {
    return _ord_lt_<T>(*this, that);
}

template<typename T>
requires GenericType<T>
inline Function<Ord<T>, Ord<T>, Bool> _ord_eq_(
    std::make_shared<BinaryOp>("=="));

template<typename T>
requires GenericType<T>
inline Bool Ord<T>::operator==(const Ord<T>& that) const {
    return _ord_eq_<T>(*this, that);
}


inline Function<Ord<generic::a>, Ord<generic::a>, Ord<generic::a>> max =
    [] (const auto& x, const auto& y) {
        return ifthenelse(x > y, x, y);
    };


inline Function<Ord<generic::a>, Ord<generic::a>, Ord<generic::a>> min =
    [] (const auto& x, const auto& y) {
        return ifthenelse(x < y, x, y);
    };


} // namespace funjit
