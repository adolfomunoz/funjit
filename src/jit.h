#pragma once

#include "generator.h"
#include "float.h"
#include "bool.h"

namespace funjit {
    /**
     * @brief This function is not meant to be called directly by users
     * but it is useful for testing and debugging. 
     * 
     * It takes a funjit type, generates the corresponding C++ code,
     * 
     * @tparam T 
     * @param gen 
     * @param value 
     * @return std::string 
     */
    template<typename T>
    std::string code(Generator& gen,const T& value) {
        gen.reset();
        return gen.code(native<T>::type_name(), "jit_func", value.generate(gen));
    }

    template<typename T>
    native<T>::type jit(Generator& gen, const T& value) {
        gen.reset();
        std::string generated_code = code(gen, value);
        void* raw_func_ptr = gen.raw_function_pointer("jit_func", generated_code);
        using JitFuncType = native<T>::type(*)();
        auto typed_func_ptr = reinterpret_cast<JitFuncType>(raw_func_ptr);
        return typed_func_ptr();
    }   
} // namespace funjit