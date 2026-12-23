#pragma once
#include "bool.h"
#include "float.h"
#include "integer.h"
#include "function.h"

namespace funjit {

// Helper: builds a C++ function pointer type from a funjit return type and arguments tuple.
template<typename R, typename ArgsTuple>
struct native_function_ptr;

template<typename R, typename... FArgs>
struct native_function_ptr<R, std::tuple<FArgs...>> {
    using type = typename native<R>::type(*)(typename native<FArgs>::type...);
};

/** 
 * @brief This struct are the type traits that link the funjit type to the 
 * specific C++ native type. Must be specialized at every funjit type.
 */
template<typename T>
struct native {
    using type = void;
    static const char* type_name() { return "void"; }
};

/**
 * @brief Specialization of the native type traits for our Bool type.
 */
template<>
struct native<Bool> {
    using type = bool;
    static const char* type_name() { return "bool"; }
};

/**
 * @brief Specialization of the native type traits for our Float type.
 * This helps the code generator to identify the correct C++ type.
 */
template<>
struct native<Float> {
    using type = float;
    static const char* type_name() { return "float"; }
};

template<>
struct native<Integer> {
    using type = int;
    static const char* type_name() { return "int"; }
};

/**
 * @brief Specialization of the native type traits for a concrete funjit Function.
 * The native type is a C++ function pointer whose return and parameter types are
 * the native equivalents of the funjit types.
 */
template<typename... Args>
requires (ConcreteType<Args> && ...)
struct native<Function<Args...>> {
    using F = Function<Args...>;
    using type = typename native_function_ptr<
        typename F::return_type,
        typename F::arguments_tuple
    >::type;
};

} // namespace funjit
