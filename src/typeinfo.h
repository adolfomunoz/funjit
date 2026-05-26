#pragma once
#include "type.h"
#include "generic.h"
#include "function.h"
#include "float.h"
#include "bool.h"

namespace funjit {

template<typename T>
struct TypeInfo {
    static std::string name() {
        return "unknown";
    }
};

template<>
struct TypeInfo<generic::a> {
    static std::string name() {
        return "a";
    }
};

template<>
struct TypeInfo<generic::b> {
    static std::string name() {
        return "b";
    }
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

template<>
struct TypeInfo<generic::c> {
    static std::string name() {
        return "c";
    }
};

template<>
struct TypeInfo<generic::d> {
    static std::string name() {
        return "d";
    }
};

template<>
struct TypeInfo<generic::e> {
    static std::string name() {
        return "e";
    }
};

template<>
struct TypeInfo<generic::f> {
    static std::string name() {
        return "f";
    }
};

template<>
struct TypeInfo<generic::g> {
    static std::string name() {
        return "g";
    }
};

template<>
struct TypeInfo<generic::h> {
    static std::string name() {
        return "h";
    }
};

template<>
struct TypeInfo<generic::i> {
    static std::string name() {
        return "i";
    }
};

template<>
struct TypeInfo<generic::j> {
    static std::string name() {
        return "j";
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
} // namespace funjit