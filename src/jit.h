#pragma once

#include "generator.h"
#include "float.h"
#include "bool.h"
#include "native.h"

namespace funjit {

// For scalar native types: wrap in a no-arg function pointer and call it.
template<typename NativeT>
struct JitInvoker {
    using FuncType = NativeT(*)();
    static NativeT invoke(void* ptr) {
        return reinterpret_cast<FuncType>(ptr)();
    }
};

// For native function pointer types: cast directly and return without calling.
template<typename R, typename... Args>
struct JitInvoker<R(*)(Args...)> {
    using FuncType = R(*)(Args...);
    static FuncType invoke(void* ptr) {
        return reinterpret_cast<FuncType>(ptr);
    }
};

template<typename T>
native<T>::type jit(Generator& gen, const T& value) {
    gen.reset();
    std::string generated_code = gen.code(value);
    void* raw_func_ptr = gen.raw_function_pointer("funjit", generated_code);
    return JitInvoker<typename native<T>::type>::invoke(raw_func_ptr);
} 
  
} // namespace funjit