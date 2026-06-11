#pragma once

#include "eq.h"
#include "float.h"
#include "bool.h"
#include "function.h"

namespace funjit {

struct SectionWildcard {} _;

inline Function<Float, Float, Float> operator+(const SectionWildcard& a, const SectionWildcard& b) {
    return Function<Float, Float, Float>([=](Float x, Float y) { return x + y; });
}

// We define these with the wildcard in both positions (first on the left and then on the right).
inline Function<Float, Float> operator+(const SectionWildcard& a, const Float& b) {
    return Function<Float, Float>([b](const Float& x) { return x + b; });
}

inline Function<Float, Float> operator+(const Float& a, const SectionWildcard& b) {
    return Function<Float, Float>([a](Float x) { return a + x; });
}

inline Function<Float, Float, Float> operator-(const SectionWildcard& a, const SectionWildcard& b) {
    return Function<Float, Float, Float>([=](Float x, Float y) { return x - y; });
}

inline Function<Float, Float> operator-(const SectionWildcard& a, const Float& b) {
    return Function<Float, Float>([=](Float x) { return x - b; });
}

inline Function<Float, Float> operator-(const Float& a, const SectionWildcard& b) {
    return Function<Float, Float>([=](Float x) { return a - x; });
}

inline Function<Float, Float, Float> operator*(const SectionWildcard& a, const SectionWildcard& b) {
    return Function<Float, Float, Float>([=](Float x, Float y) { return x * y; });
}

inline Function<Float, Float> operator*(const SectionWildcard& a, const Float& b) {
    return Function<Float, Float>([=](Float x) { return x * b; });
}

inline Function<Float, Float> operator*(const Float& a, const SectionWildcard& b) {
    return Function<Float, Float>([=](Float x) { return a * x; });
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

inline Function<Float, Bool> operator==(const SectionWildcard& a, const Float& b) {
    return Function<Float, Bool>([=](Float x) { return x == b; });
}

inline Function<Float, Bool> operator==(const Float& a, const SectionWildcard& b) {
    return Function<Float, Bool>([=](Float x) { return a == x; });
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

inline Function<Float, Bool> operator<(const SectionWildcard& a, const Float& b) {
    return Function<Float, Bool>([=](Float x) { return x < b; });
}

inline Function<Float, Bool> operator<(const Float& a, const SectionWildcard& b) {
    return Function<Float, Bool>([=](Float x) { return a < x; });
}

inline Function<Float, Float, Bool> operator>(const SectionWildcard& a, const SectionWildcard& b) {
    return Function<Float, Float, Bool>([=](Float x, Float y) { return x > y; });
}

inline Function<Float, Bool> operator>(const SectionWildcard& a, const Float& b) {
    return Function<Float, Bool>([=](Float x) { return x > b; });
}

inline Function<Float, Bool> operator>(const Float& a, const SectionWildcard& b) {
    return Function<Float, Bool>([=](Float x) { return a > x; });
}

inline Function<Float, Float, Bool> operator<=(const SectionWildcard& a, const SectionWildcard& b) {
    return Function<Float, Float, Bool>([=](Float x, Float y) { return x <= y; });
}

inline Function<Float, Bool> operator<=(const SectionWildcard& a, const Float& b) {
    return Function<Float, Bool>([=](Float x) { return x <= b; });
}

inline Function<Float, Bool> operator<=(const Float& a, const SectionWildcard& b) {
    return Function<Float, Bool>([=](Float x) { return a <= x; });
}

inline Function<Float, Float, Bool> operator>=(const SectionWildcard& a, const SectionWildcard& b) {
    return Function<Float, Float, Bool>([=](Float x, Float y) { return x >= y; });
}

inline Function<Float, Bool> operator>=(const SectionWildcard& a, const Float& b) {
    return Function<Float, Bool>([=](Float x) { return x >= b; });
}

inline Function<Float, Bool> operator>=(const Float& a, const SectionWildcard& b) {
    return Function<Float, Bool>([=](Float x) { return a >= x; });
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