#pragma once

#include "num.h"
#include "ord.h"

namespace funjit {

/** Real is a typeclass for types that are both numeric and ordered, inspired by Haskell's Real typeclass */



/** CRTP for Real instances. */
template<typename T>
class InstanceReal {
};

/** Concept for Real — requires both Num and Ord */
template<typename T>
concept ConceptReal = ConceptNum<T> && ConceptOrd<T>;


/** Typeclass wrapper, a Generic placeholder */
template<typename T>
requires GenericType<T>
class Real : public Generic, public InstanceNum<Real<T>>, public InstanceEq<Real<T>>, public InstanceOrd<Real<T>> {
public:
    using Generic::Generic;
    static std::string generic_name() { return T::generic_name(); }
    std::string variable_name() const override { return generic_name(); }

    template<typename U>
    static constexpr bool satisfies = ConceptReal<U>;

    Real<T> operator+(const Real<T>& that) const;
    Real<T> operator-(const Real<T>& that) const;
    Real<T> operator*(const Real<T>& that) const;
    Real<T> operator-() const;
    Bool operator==(const Real<T>& that) const;
    Bool operator<(const Real<T>& that) const;
};

template<typename T>
requires GenericType<T>
inline Function<Real<T>, Real<T>, Real<T>> _real_plus_(
    std::make_shared<BinaryOp>("+"));

template<typename T>
requires GenericType<T>
inline Real<T> Real<T>::operator+(const Real<T>& that) const {
    return _real_plus_<T>(*this, that);
}

template<typename T>
requires GenericType<T>
inline Function<Real<T>, Real<T>, Real<T>> _real_minus_(
    std::make_shared<BinaryOp>("-"));

template<typename T>
requires GenericType<T>
inline Real<T> Real<T>::operator-(const Real<T>& that) const {
    return _real_minus_<T>(*this, that);
}

template<typename T>
requires GenericType<T>
inline Function<Real<T>, Real<T>, Real<T>> _real_mul_(
    std::make_shared<BinaryOp>("*"));

template<typename T>
requires GenericType<T>
inline Real<T> Real<T>::operator*(const Real<T>& that) const {
    return _real_mul_<T>(*this, that);
}

template<typename T>
requires GenericType<T>
inline Function<Real<T>, Real<T>> _real_negate_(
    std::make_shared<PrimitiveFunction>("-"));

template<typename T>
requires GenericType<T>
inline Real<T> Real<T>::operator-() const {
    return _real_negate_<T>(*this);
}

template<typename T>
requires GenericType<T>
inline Function<Real<T>, Real<T>, Bool> _real_lt_(
    std::make_shared<BinaryOp>("<"));

template<typename T>
requires GenericType<T>
inline Bool Real<T>::operator<(const Real<T>& that) const {
    return _real_lt_<T>(*this, that);
}

template<typename T>
requires GenericType<T>
inline Function<Real<T>, Real<T>, Bool> _real_eq_(
    std::make_shared<BinaryOp>("=="));

template<typename T>
requires GenericType<T>
inline Bool Real<T>::operator==(const Real<T>& that) const {
    return _real_eq_<T>(*this, that);
}


inline Function<Real<generic::a>, Real<generic::a>> abs =
    [](const auto& a) {
        return ifthenelse(a < -a, -a, a);
    };

} // namespace funjit