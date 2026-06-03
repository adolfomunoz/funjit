#pragma once

#include "generator.h"
#include "float.h"
#include "bool.h"

namespace funjit {
    template<typename T>
    native<T>::type jit(Generator& gen, const T& value) {
        gen.reset();
        std::string generated_code = gen.code(value);
        void* raw_func_ptr = gen.raw_function_pointer("funjit", generated_code);
        using JitFuncType = native<T>::type(*)();
        auto typed_func_ptr = reinterpret_cast<JitFuncType>(raw_func_ptr);
        return typed_func_ptr();
    }   
} // namespace funjit