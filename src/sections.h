#pragma once

#include "eq.h"
#include "float.h"
#include "integer.h"
#include "bool.h"
#include "function.h"

namespace funjit {

struct SectionWildcard {} _;

/** We will need to define a generic operator+ better 
 * using Num<generic::a> as parameter types.
 */
inline Function<Float, Float, Float> operator+(const SectionWildcard& a, const SectionWildcard& b) {
    return Function<Float, Float, Float>([=](Float x, Float y) { return x + y; });
}

// We define these with the wildcard in both positions (first on the left and then on the right).
template<typename T>
requires ConceptNum<T>
inline Function<T, T> operator+(const SectionWildcard& a, const T& b) {
    return Function<T, T>([=](const T& x) { return x + b; });
}

inline Function<Float,Float> operator+(const SectionWildcard& a, const Float& b) {
    return Function<Float,Float>([=](const Float& x) { return x + b; });
}

inline Function<Integer,Integer> operator+(const SectionWildcard& a, const Integer& b) {
    return Function<Integer,Integer>([=](const Integer& x) { return x + b; });
}

template<typename T>
requires ConceptNum<T>
inline Function<T, T> operator+(const T& a, const SectionWildcard& b) {
    return Function<T, T>([a](const T& x) { return a + x; });
}

inline Function<Float,Float> operator+(const Float& a, const SectionWildcard& b) {
    return Function<Float,Float>([a](const Float& x) { return a + x; });
}

inline Function<Integer,Integer> operator+(const Integer& a, const SectionWildcard& b) {
    return Function<Integer,Integer>([a](const Integer& x) { return a + x; });
}

template<typename T>
requires std::floating_point<T>
inline Function<Float,Float> operator+(const SectionWildcard& a, T b) {
    return Function<Float,Float>([b](const Float& x) { return x + Float(b); });
}
template<typename T>
requires std::integral<T>
inline Function<Integer,Integer> operator+(const SectionWildcard& a, T b) {
    return Function<Integer,Integer>([b](const Integer& x) { return x + Integer(b); });
}
template<typename T>
requires std::floating_point<T>
inline Function<Float,Float> operator+(T a, const SectionWildcard& b) {
    return Function<Float,Float>([a](const Float& x) { return Float(a) + x; });
}
template<typename T>
requires std::integral<T>
inline Function<Integer,Integer> operator+(T a, const SectionWildcard& b) {
    return Function<Integer,Integer>([a](const Integer& x) { return Integer(a) + x; });
}

inline Function<Float, Float, Float> operator-(const SectionWildcard& a, const SectionWildcard& b) {
    return Function<Float, Float, Float>([=](Float x, Float y) { return x - y; });
}

template<typename T>
requires ConceptNum<T>
inline Function<T, T> operator-(const SectionWildcard& a, const T& b) {
    return Function<T, T>([=](const T& x) { return x - b; });
}

inline Function<Float, Float> operator-(const SectionWildcard& a, const Float& b) {
    return Function<Float, Float>([=](const Float& x) { return x - b; });
}

inline Function<Integer, Integer> operator-(const SectionWildcard& a, const Integer& b) {
    return Function<Integer, Integer>([=](const Integer& x) { return x - b; });
}

template<typename T>
requires ConceptNum<T>
inline Function<T, T> operator-(const T& a, const SectionWildcard& b) {
    return Function<T, T>([a](const T& x) { return a - x; });
}

inline Function<Float, Float> operator-(const Float& a, const SectionWildcard& b) {
    return Function<Float, Float>([a](const Float& x) { return a - x; });
}

inline Function<Integer, Integer> operator-(const Integer& a, const SectionWildcard& b) {
    return Function<Integer, Integer>([a](const Integer& x) { return a - x; });
}

template<typename T>
requires std::floating_point<T>
inline Function<Float,Float> operator-(const SectionWildcard& a, T b) {
    return Function<Float,Float>([b](const Float& x) { return x - Float(b); });
}
template<typename T>
requires std::integral<T>
inline Function<Integer,Integer> operator-(const SectionWildcard& a, T b) {
    return Function<Integer,Integer>([b](const Integer& x) { return x - Integer(b); });
}
template<typename T>
requires std::floating_point<T>
inline Function<Float,Float> operator-(T a, const SectionWildcard& b) {
    return Function<Float,Float>([a](const Float& x) { return Float(a) - x; });
}
template<typename T>
requires std::integral<T>
inline Function<Integer,Integer> operator-(T a, const SectionWildcard& b) {
    return Function<Integer,Integer>([a](const Integer& x) { return Integer(a) - x; });
}

inline Function<Float, Float, Float> operator*(const SectionWildcard& a, const SectionWildcard& b) {
    return Function<Float, Float, Float>([=](Float x, Float y) { return x * y; });
}

template<typename T>
requires ConceptNum<T>
inline Function<T, T> operator*(const SectionWildcard& a, const T& b) {
    return Function<T, T>([=](const T& x) { return x * b; });
} 

inline Function<Float, Float> operator*(const SectionWildcard& a, const Float& b) {
    return Function<Float, Float>([=](const Float& x) { return x * b; });
}

inline Function<Integer, Integer> operator*(const SectionWildcard& a, const Integer& b) {
    return Function<Integer, Integer>([=](const Integer& x) { return x * b; });
}

template<typename T>
requires ConceptNum<T>
inline Function<T, T> operator*(const T& a, const SectionWildcard& b) {
    return Function<T, T>([a](const T& x) { return a * x; });
}

inline Function<Float, Float> operator*(const Float& a, const SectionWildcard& b) {
    return Function<Float, Float>([a](const Float& x) { return a * x; });
}

inline Function<Integer, Integer> operator*(const Integer& a, const SectionWildcard& b) {
    return Function<Integer, Integer>([a](const Integer& x) { return a * x; });
}

template<typename T>
requires std::floating_point<T>
inline Function<Float,Float> operator*(const SectionWildcard& a, T b) {
    return Function<Float,Float>([b](const Float& x) { return x * Float(b); });
}
template<typename T>
requires std::integral<T>
inline Function<Integer,Integer> operator*(const SectionWildcard& a, T b) {
    return Function<Integer,Integer>([b](const Integer& x) { return x * Integer(b); });
}
template<typename T>
requires std::floating_point<T>
inline Function<Float,Float> operator*(T a, const SectionWildcard& b) {
    return Function<Float,Float>([a](const Float& x) { return Float(a) * x; });
}
template<typename T>
requires std::integral<T>
inline Function<Integer,Integer> operator*(T a, const SectionWildcard& b) {
    return Function<Integer,Integer>([a](const Integer& x) { return Integer(a) * x; });
}

inline Function<Float, Float, Float> operator/(const SectionWildcard& a, const SectionWildcard& b) {
    return Function<Float, Float, Float>([=](Float x, Float y) { return x / y; });
}

inline Function<Float, Float> operator/(const SectionWildcard& a, const Float& b) {
    return Function<Float, Float>([=](Float x) { return x / b; });
}

inline Function<Float, Float> operator/(const Float& a, const SectionWildcard& b) {
    return Function<Float, Float>([=](Float x) { return a / x; });
}

// Float comparison operators

inline Function<Float, Float, Bool> operator==(const SectionWildcard& a, const SectionWildcard& b) {
    return Function<Float, Float, Bool>([=](Float x, Float y) { return x == y; });
}

template<typename T>
requires ConceptEq<T>
inline Function<T, Bool> operator==(const SectionWildcard& a, const T& b) {
    return Function<T, Bool>([=](const T& x) { return x == b; });
}

inline Function<Float, Bool> operator==(const SectionWildcard& a, const Float& b) {
    return Function<Float, Bool>([=](const Float& x) { return x == b; });
}

inline Function<Integer, Bool> operator==(const SectionWildcard& a, const Integer& b) {
    return Function<Integer, Bool>([=](const Integer& x) { return x == b; });
}

template<typename T>
requires ConceptEq<T>
inline Function<T, Bool> operator==(const T& a, const SectionWildcard& b) {
    return Function<T, Bool>([=](const T& x) { return a == x; });
}

inline Function<Float, Bool> operator==(const Float& a, const SectionWildcard& b) {
    return Function<Float, Bool>([=](const Float& x) { return a == x; });
}

inline Function<Integer, Bool> operator==(const Integer& a, const SectionWildcard& b) {
    return Function<Integer, Bool>([=](const Integer& x) { return a == x; });
}

template<typename T>
requires std::floating_point<T>
inline Function<Float,Bool> operator==(const SectionWildcard& a, T b) {
    return Function<Float,Bool>([b](const Float& x) { return x == Float(b); });
}
template<typename T>
requires std::integral<T>
inline Function<Integer,Bool> operator==(const SectionWildcard& a, T b) {
    return Function<Integer,Bool>([b](const Integer& x) { return x == Integer(b); });
}
template<typename T>
requires std::floating_point<T>
inline Function<Float,Bool> operator==(T a, const SectionWildcard& b) {
    return Function<Float,Bool>([a](const Float& x) { return Float(a) == x; });
}
template<typename T>
requires std::integral<T>
inline Function<Integer,Bool> operator==(T a, const SectionWildcard& b) {
    return Function<Integer,Bool>([a](const Integer& x) { return Integer(a) == x; });
}

/*
inline Function<Float, Float, Bool> operator!=(const SectionWildcard& a, const SectionWildcard& b) {
    return Function<Float, Float, Bool>([=](Float x, Float y) { return x != y; });
}

inline Function<Float, Bool> operator!=(const SectionWildcard& a, const Float& b) {
    return Function<Float, Bool>([=](Float x) { return x != b; });
}

inline Function<Float, Bool> operator!=(const Float& a, const SectionWildcard& b) {
    return Function<Float, Bool>([=](Float x) { return a != x; });
}
*/ 

inline Function<Float, Float, Bool> operator<(const SectionWildcard& a, const SectionWildcard& b) {
    return Function<Float, Float, Bool>([=](Float x, Float y) { return x < y; });
}

template<typename T>
requires ConceptOrd<T>
inline Function<T, Bool> operator<(const SectionWildcard& a, const T& b) {
    return Function<T, Bool>([=](const T& x) { return x < b; });
} 

inline Function<Float, Bool> operator<(const SectionWildcard& a, const Float& b) {
    return Function<Float, Bool>([=](const Float& x) { return x < b; });
}

inline Function<Integer, Bool> operator<(const SectionWildcard& a, const Integer& b) {
    return Function<Integer, Bool>([=](const Integer& x) { return x < b; });
}

template<typename T>
requires ConceptOrd<T>
inline Function<T, Bool> operator<(const T& a, const SectionWildcard& b) {
    return Function<T, Bool>([=](const T& x) { return a < x; });
}

inline Function<Float, Bool> operator<(const Float& a, const SectionWildcard& b) {
    return Function<Float, Bool>([=](const Float& x) { return a < x; });
}

inline Function<Integer, Bool> operator<(const Integer& a, const SectionWildcard& b) {
    return Function<Integer, Bool>([=](const Integer& x) { return a < x; });
}

template<typename T>
requires std::floating_point<T>
inline Function<Float,Bool> operator<(const SectionWildcard& a, T b) {
    return Function<Float,Bool>([b](const Float& x) { return x < Float(b); });
}
template<typename T>
requires std::integral<T>
inline Function<Integer,Bool> operator<(const SectionWildcard& a, T b) {
    return Function<Integer,Bool>([b](const Integer& x) { return x < Integer(b); });
}
template<typename T>
requires std::floating_point<T>
inline Function<Float,Bool> operator<(T a, const SectionWildcard& b) {
    return Function<Float,Bool>([a](const Float& x) { return Float(a) < x; });
}
template<typename T>
requires std::integral<T>
inline Function<Integer,Bool> operator<(T a, const SectionWildcard& b) {
    return Function<Integer,Bool>([a](const Integer& x) { return Integer(a) < x; });
}

inline Function<Float, Float, Bool> operator>(const SectionWildcard& a, const SectionWildcard& b) {
    return Function<Float, Float, Bool>([=](Float x, Float y) { return x > y; });
}

template<typename T>
requires ConceptOrd<T>
inline Function<T, Bool> operator>(const SectionWildcard& a, const T& b) {
    return Function<T, Bool>([=](const T& x) { return x > b; });
}

inline Function<Float, Bool> operator>(const SectionWildcard& a, const Float& b) {
    return Function<Float, Bool>([=](const Float& x) { return x > b; });
}

inline Function<Integer, Bool> operator>(const SectionWildcard& a, const Integer& b) {
    return Function<Integer, Bool>([=](const Integer& x) { return x > b; });
}

template<typename T>
requires ConceptOrd<T>
inline Function<T, Bool> operator>(const T& a, const SectionWildcard& b) {
    return Function<T, Bool>([=](const T& x) { return a > x; });
}

inline Function<Float, Bool> operator>(const Float& a, const SectionWildcard& b) {
    return Function<Float, Bool>([=](const Float& x) { return a > x; });
}

inline Function<Integer, Bool> operator>(const Integer& a, const SectionWildcard& b) {
    return Function<Integer, Bool>([=](const Integer& x) { return a > x; });
}

template<typename T>
requires std::floating_point<T>
inline Function<Float,Bool> operator>(const SectionWildcard& a, T b) {
    return Function<Float,Bool>([b](const Float& x) { return x > Float(b); });
}
template<typename T>
requires std::integral<T>
inline Function<Integer,Bool> operator>(const SectionWildcard& a, T b) {
    return Function<Integer,Bool>([b](const Integer& x) { return x > Integer(b); });
}
template<typename T>
requires std::floating_point<T>
inline Function<Float,Bool> operator>(T a, const SectionWildcard& b) {
    return Function<Float,Bool>([a](const Float& x) { return Float(a) > x; });
}
template<typename T>
requires std::integral<T>
inline Function<Integer,Bool> operator>(T a, const SectionWildcard& b) {
    return Function<Integer,Bool>([a](const Integer& x) { return Integer(a) > x; });
}

template<typename T>
requires ConceptOrd<T>
inline Function<T, Bool> operator<=(const SectionWildcard& a, const T& b) {
    return Function<T, Bool>([=](const T& x) { return x <= b; });
}

inline Function<Float, Bool> operator<=(const SectionWildcard& a, const Float& b) {
    return Function<Float, Bool>([=](const Float& x) { return x <= b; });
}

inline Function<Integer, Bool> operator<=(const SectionWildcard& a, const Integer& b) {
    return Function<Integer, Bool>([=](const Integer& x) { return x <= b; });
}

template<typename T>
requires ConceptOrd<T>
inline Function<T, Bool> operator<=(const T& a, const SectionWildcard& b) {
    return Function<T, Bool>([=](const T& x) { return a <= x; });
}

inline Function<Float, Bool> operator<=(const Float& a, const SectionWildcard& b) {
    return Function<Float, Bool>([=](const Float& x) { return a <= x; });
}

inline Function<Integer, Bool> operator<=(const Integer& a, const SectionWildcard& b) {
    return Function<Integer, Bool>([=](const Integer& x) { return a <= x; });
}

template<typename T>
requires std::floating_point<T>
inline Function<Float,Bool> operator<=(const SectionWildcard& a, T b) {
    return Function<Float,Bool>([b](const Float& x) { return x <= Float(b); });
}
template<typename T>
requires std::integral<T>
inline Function<Integer,Bool> operator<=(const SectionWildcard& a, T b) {
    return Function<Integer,Bool>([b](const Integer& x) { return x <= Integer(b); });
}
template<typename T>
requires std::floating_point<T>
inline Function<Float,Bool> operator<=(T a, const SectionWildcard& b) {
    return Function<Float,Bool>([a](const Float& x) { return Float(a) <= x; });
}
template<typename T>
requires std::integral<T>
inline Function<Integer,Bool> operator<=(T a, const SectionWildcard& b) {
    return Function<Integer,Bool>([a](const Integer& x) { return Integer(a) <= x; });
}

template<typename T>
requires ConceptOrd<T>
inline Function<T, Bool> operator>=(const SectionWildcard& a, const T& b) {
    return Function<T, Bool>([=](const T& x) { return x >= b; });
}

inline Function<Float, Bool> operator>=(const SectionWildcard& a, const Float& b) {
    return Function<Float, Bool>([=](const Float& x) { return x >= b; });
}

inline Function<Integer, Bool> operator>=(const SectionWildcard& a, const Integer& b) {
    return Function<Integer, Bool>([=](const Integer& x) { return x >= b; });
}

template<typename T>
requires ConceptOrd<T>
inline Function<T, Bool> operator>=(const T& a, const SectionWildcard& b) {
    return Function<T, Bool>([=](const T& x) { return a >= x; });
}

inline Function<Float, Bool> operator>=(const Float& a, const SectionWildcard& b) {
    return Function<Float, Bool>([=](const Float& x) { return a >= x; });
}

inline Function<Integer, Bool> operator>=(const Integer& a, const SectionWildcard& b) {
    return Function<Integer, Bool>([=](const Integer& x) { return a >= x; });
}

template<typename T>
requires std::floating_point<T>
inline Function<Float,Bool> operator>=(const SectionWildcard& a, T b) {
    return Function<Float,Bool>([b](const Float& x) { return x >= Float(b); });
}
template<typename T>
requires std::integral<T>
inline Function<Integer,Bool> operator>=(const SectionWildcard& a, T b) {
    return Function<Integer,Bool>([b](const Integer& x) { return x >= Integer(b); });
}
template<typename T>
requires std::floating_point<T>
inline Function<Float,Bool> operator>=(T a, const SectionWildcard& b) {
    return Function<Float,Bool>([a](const Float& x) { return Float(a) >= x; });
}
template<typename T>
requires std::integral<T>
inline Function<Integer,Bool> operator>=(T a, const SectionWildcard& b) {
    return Function<Integer,Bool>([a](const Integer& x) { return Integer(a) >= x; });
}


// Bool operators

inline Function<Bool, Bool, Bool> operator&&(const SectionWildcard& a, const SectionWildcard& b) {
    return Function<Bool, Bool, Bool>([=](Bool x, Bool y) { return x && y; });
}

inline Function<Bool, Bool> operator&&(const SectionWildcard& a, const Bool& b) {
    return Function<Bool, Bool>([=](Bool x) { return x && b; });
}

inline Function<Bool, Bool> operator&&(const Bool& a, const SectionWildcard& b) {
    return Function<Bool, Bool>([=](Bool x) { return a && x; });
}

inline Function<Bool, Bool, Bool> operator||(const SectionWildcard& a, const SectionWildcard& b) {
    return Function<Bool, Bool, Bool>([=](Bool x, Bool y) { return x || y; });
}

inline Function<Bool, Bool> operator||(const SectionWildcard& a, const Bool& b) {
    return Function<Bool, Bool>([=](Bool x) { return x || b; });
}

inline Function<Bool, Bool> operator||(const Bool& a, const SectionWildcard& b) {
    return Function<Bool, Bool>([=](Bool x) { return a || x; });
}


}