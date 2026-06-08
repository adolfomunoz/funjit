#pragma once

#include "float.h"
#include "bool.h"
#include "function.h"

namespace funjit {

struct SectionWildcard {} _;

inline Function<Float, Float, Float> operator+(SectionWildcard a, SectionWildcard b) {
    return Function<Float, Float, Float>([=](Float x, Float y) { return x + y; });
}

inline Function<Float, Float> operator+(SectionWildcard a, Float b) {
    return Function<Float, Float>([=](Float x) { return x + b; });
}

inline Function<Float, Float> operator+(Float a, SectionWildcard b) {
    return Function<Float, Float>([=](Float x) { return a + x; });
}

inline Function<Float, Float, Float> operator-(SectionWildcard a, SectionWildcard b) {
    return Function<Float, Float, Float>([=](Float x, Float y) { return x - y; });
}

inline Function<Float, Float> operator-(SectionWildcard a, Float b) {
    return Function<Float, Float>([=](Float x) { return x - b; });
}

inline Function<Float, Float> operator-(Float a, SectionWildcard b) {
    return Function<Float, Float>([=](Float x) { return a - x; });
}

inline Function<Float, Float, Float> operator*(SectionWildcard a, SectionWildcard b) {
    return Function<Float, Float, Float>([=](Float x, Float y) { return x * y; });
}

inline Function<Float, Float> operator*(SectionWildcard a, Float b) {
    return Function<Float, Float>([=](Float x) { return x * b; });
}

inline Function<Float, Float> operator*(Float a, SectionWildcard b) {
    return Function<Float, Float>([=](Float x) { return a * x; });
}

inline Function<Float, Float, Float> operator/(SectionWildcard a, SectionWildcard b) {
    return Function<Float, Float, Float>([=](Float x, Float y) { return x / y; });
}

inline Function<Float, Float> operator/(SectionWildcard a, Float b) {
    return Function<Float, Float>([=](Float x) { return x / b; });
}

inline Function<Float, Float> operator/(Float a, SectionWildcard b) {
    return Function<Float, Float>([=](Float x) { return a / x; });
}

// Float comparison operators

inline Function<Float, Float, Bool> operator==(SectionWildcard a, SectionWildcard b) {
    return Function<Float, Float, Bool>([=](Float x, Float y) { return x == y; });
}

inline Function<Float, Bool> operator==(SectionWildcard a, Float b) {
    return Function<Float, Bool>([=](Float x) { return x == b; });
}

inline Function<Float, Bool> operator==(Float a, SectionWildcard b) {
    return Function<Float, Bool>([=](Float x) { return a == x; });
}

inline Function<Float, Float, Bool> operator!=(SectionWildcard a, SectionWildcard b) {
    return Function<Float, Float, Bool>([=](Float x, Float y) { return x != y; });
}

inline Function<Float, Bool> operator!=(SectionWildcard a, Float b) {
    return Function<Float, Bool>([=](Float x) { return x != b; });
}

inline Function<Float, Bool> operator!=(Float a, SectionWildcard b) {
    return Function<Float, Bool>([=](Float x) { return a != x; });
}

inline Function<Float, Float, Bool> operator<(SectionWildcard a, SectionWildcard b) {
    return Function<Float, Float, Bool>([=](Float x, Float y) { return x < y; });
}

inline Function<Float, Bool> operator<(SectionWildcard a, Float b) {
    return Function<Float, Bool>([=](Float x) { return x < b; });
}

inline Function<Float, Bool> operator<(Float a, SectionWildcard b) {
    return Function<Float, Bool>([=](Float x) { return a < x; });
}

inline Function<Float, Float, Bool> operator>(SectionWildcard a, SectionWildcard b) {
    return Function<Float, Float, Bool>([=](Float x, Float y) { return x > y; });
}

inline Function<Float, Bool> operator>(SectionWildcard a, Float b) {
    return Function<Float, Bool>([=](Float x) { return x > b; });
}

inline Function<Float, Bool> operator>(Float a, SectionWildcard b) {
    return Function<Float, Bool>([=](Float x) { return a > x; });
}

inline Function<Float, Float, Bool> operator<=(SectionWildcard a, SectionWildcard b) {
    return Function<Float, Float, Bool>([=](Float x, Float y) { return x <= y; });
}

inline Function<Float, Bool> operator<=(SectionWildcard a, Float b) {
    return Function<Float, Bool>([=](Float x) { return x <= b; });
}

inline Function<Float, Bool> operator<=(Float a, SectionWildcard b) {
    return Function<Float, Bool>([=](Float x) { return a <= x; });
}

inline Function<Float, Float, Bool> operator>=(SectionWildcard a, SectionWildcard b) {
    return Function<Float, Float, Bool>([=](Float x, Float y) { return x >= y; });
}

inline Function<Float, Bool> operator>=(SectionWildcard a, Float b) {
    return Function<Float, Bool>([=](Float x) { return x >= b; });
}

inline Function<Float, Bool> operator>=(Float a, SectionWildcard b) {
    return Function<Float, Bool>([=](Float x) { return a >= x; });
}

// Bool operators

inline Function<Bool, Bool, Bool> operator&&(SectionWildcard a, SectionWildcard b) {
    return Function<Bool, Bool, Bool>([=](Bool x, Bool y) { return x && y; });
}

inline Function<Bool, Bool> operator&&(SectionWildcard a, Bool b) {
    return Function<Bool, Bool>([=](Bool x) { return x && b; });
}

inline Function<Bool, Bool> operator&&(Bool a, SectionWildcard b) {
    return Function<Bool, Bool>([=](Bool x) { return a && x; });
}

inline Function<Bool, Bool, Bool> operator||(SectionWildcard a, SectionWildcard b) {
    return Function<Bool, Bool, Bool>([=](Bool x, Bool y) { return x || y; });
}

inline Function<Bool, Bool> operator||(SectionWildcard a, Bool b) {
    return Function<Bool, Bool>([=](Bool x) { return x || b; });
}

inline Function<Bool, Bool> operator||(Bool a, SectionWildcard b) {
    return Function<Bool, Bool>([=](Bool x) { return a || x; });
}


}