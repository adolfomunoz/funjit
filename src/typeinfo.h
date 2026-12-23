#pragma once
#include "type.h"
#include "generic.h"
#include "function.h"
#include "float.h"
#include "integer.h"
#include "bool.h"

namespace funjit {

template<typename T>
struct TypeInfo {
    static std::string name() {
        return "unknown";
    }
};

template<typename T>
requires GenericType<T>
struct TypeInfo<T> {
    static std::string name() {
        return T::generic_name();
    }
};

template<template<typename> typename Typeclass, typename T>
requires GenericType<T>
struct TypeInfo<Typeclass<T>> {
    static std::string name() {
        return T::generic_name();
    }
};


template<>
struct TypeInfo<Integer> {
    static std::string name() { return "Integer"; }
};

template<>
struct TypeInfo<Float> {
    static std::string name() {
        return "Float";
    }
};

template<>
struct TypeInfo<Bool> {
    static std::string name() {
        return "Bool";
    }
};


// Helper to get an arg's name, wrapping Function types in parentheses.
// The Function specialization is defined after TypeInfo<Function<...>>,
// but is visible at every call site because this is a header.
template<typename T>
struct TypeName {
    static std::string get() { return TypeInfo<T>::name(); }
};

template<typename... Args>
struct TypeInfo<Function<Args...>> {
    static std::string name() {
        std::string result;
        std::string sep;
        ((result += sep + TypeName<Args>::get(), sep = " -> "), ...);
        return result;
    }
};

template<typename... FArgs>
struct TypeName<Function<FArgs...>> {
    static std::string get() { return "(" + TypeInfo<Function<FArgs...>>::name() + ")"; }
};

template<typename T>
struct TypeOf {
    std::string name() const { return TypeInfo<T>::name(); }
};

template<typename T>
TypeOf<T> type_of(const T&) { return {}; }


} // namespace funjit
