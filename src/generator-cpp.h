#pragma once

#include "generator.h"
#include <set>
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <stdexcept>
#include <filesystem>
#include <string>
#include <list>

// Platform-specific headers for dynamic loading
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <dlfcn.h>
#endif

namespace funjit {
class GeneratorCpp : public Generator {
    std::string header;
    GeneratorCpp* parent = nullptr; // For future block handling

    std::string assignments;
    std::list<std::unique_ptr<GeneratorCpp>> blocks; // For future block handling
    std::list<GeneratorCpp> nestedBlocks; // For future block handling
    std::set<std::string> declaredVariables;
    bool first_jit_call = true;
    #ifdef _WIN32  
    mutable HMODULE handle = nullptr; // Windows handle for DLL
    #else
    mutable void* handle = nullptr; // POSIX handle for .so
    #endif
public:
    void reset() override {
        assignments.clear();
        blocks.clear();
        declaredVariables.clear();
    }

    GeneratorCpp(const std::string& header = "funjit()",
        GeneratorCpp* parent = nullptr
    ) : header(header), parent(parent) {}
    
    // Destructor to ensure any loaded library is freed
    ~GeneratorCpp() {
        if (handle) {
            std::filesystem::remove("funjit_output.cpp");
            #ifdef _WIN32
            FreeLibrary(handle);
            std::filesystem::remove("funjit_output.dll");
            std::filesystem::remove("funjit_output.obj");
            std::filesystem::remove("funjit_output.exp");
            std::filesystem::remove("funjit_output.lib");            
            #else
            dlclose(handle);
            std::filesystem::remove("funjit_output.so");
            #endif
        }   
    }
private:
    bool is_declared(const std::string& var_name) const {
        bool declared = declaredVariables.find(var_name) != declaredVariables.end();
        if (!declared && parent) {
            return parent->is_declared(var_name);
        }
        return declared;
    }

public:
    virtual void assignment(const std::string& type, const std::string& var_name, 
        const std::string& expression = "") override {
        if (!type.empty()) {
            if (!is_declared(var_name)) {
                if (expression.empty()) {
                    assignments += "    " + type + " " + var_name + ";\n";
                } else {
                    assignments += "    " + type + " " + var_name + " = " + expression + ";\n";
                }
                declaredVariables.insert(var_name);
            }
        } else { // If type is empty we assume a prior declaration.
            if (!expression.empty()) {
                assignments += "    " + var_name + " = " + expression + ";\n";
            }
        }
    }

    virtual std::string code(const std::string& expression = "", const std::string& type = "") const override {
        std::stringstream sstr;
        sstr<<type<<" "<<header<<" {\n"<<assignments;
        for (const auto& block : blocks) {
            sstr << block->code();
        }
        if (!expression.empty()) {
            sstr<<"    return "<<expression<<";\n}";
        } else {
            sstr<<"}\n";
        }
        return sstr.str();
    }

    virtual Generator& block(const std::string& header) override {
        blocks.push_back(std::make_unique<GeneratorCpp>(header, this));
        return *blocks.back();
    }

    /**
     * @brief Takes raw generated C++ code, compiles it into a shared object (.so/.dll),
     * loads it dynamically, runs it, and returns the computed float value.
     */
    virtual void* raw_function_pointer(const std::string& fun_name, const std::string source_code) const override {
        const std::string src_filename = "funjit_output.cpp";

#ifdef _WIN32
        const std::string lib_filename = "funjit_output.dll";
        // Assumes MinGW (g++) is accessible in system PATH.
        // For MSVC compiler, swap to: "cl /LD /O2 funjit_output.cpp /Fe:funjit_output.dll"
        const std::string compile_cmd = "g++ -shared -O3 -o " + lib_filename + " " + src_filename;
#else
        const std::string lib_filename = "./funjit_output.so";
        // -fPIC (Position Independent Code) is mandatory for shared libraries on POSIX systems
        const std::string compile_cmd = "g++ -shared -fPIC -O3 -o " + lib_filename + " " + src_filename;
#endif

        // 1. Write source file to disk, wrapping it in extern "C"
        std::ofstream out(src_filename);
        if (!out) {
            throw std::runtime_error("JIT Error: Failed to create temporary source file.");
        }
        out << "extern \"C\" {\n" << source_code << "\n}\n";
        out.close();

        // 2. Invoke host compiler via shell subprocess
        int compile_status = std::system(compile_cmd.c_str());
        if (compile_status != 0) {
            std::filesystem::remove(src_filename);
            throw std::runtime_error("JIT Error: Compilation step failed. Is g++ installed and in your PATH?");
        }

        // 3. Load library and fetch function pointer across systems
#ifdef _WIN32
        if (handle) {
            FreeLibrary(handle);
            handle = nullptr;
        }
        handle = LoadLibraryA(lib_filename.c_str());
        if (!handle) {
            throw std::runtime_error("JIT Error: Failed to load compiled DLL.");
        }

        void* jit_func = reinterpret_cast<void*>(GetProcAddress(handle, fun_name.c_str()));
        if (!jit_func) {
            FreeLibrary(handle);
            throw std::runtime_error("JIT Error: Could not resolve symbol '" + fun_name + "'.");
        }
#else
        if (handle) {
            dlclose(handle);
            handle = nullptr;
        }
        // POSIX Linker Execution
        handle = dlopen(lib_filename.c_str(), RTLD_LAZY);
        if (!handle) {
            throw std::runtime_error("JIT Error: Failed to load .so library: " + std::string(dlerror()));
        }

        // Clear existing errors
        dlerror();

        void* jit_func = dlsym(handle, fun_name.c_str());

        const char* dlsym_error = dlerror();
        if (dlsym_error) {
            dlclose(handle);
            throw std::runtime_error("JIT Error: Could not resolve symbol '" + fun_name + "': " + std::string(dlsym_error));
        }
#endif

        return jit_func;
    }  
};

class RuntimeCompiler {
public:
    /**
     * @brief Takes raw generated C++ code, compiles it into a shared object (.so/.dll),
     * loads it dynamically, runs it, and returns the computed float value.
     */
    static float compile_and_run(const std::string& source_code) {
        const std::string src_filename = "funjit_output.cpp";

#ifdef _WIN32
        const std::string lib_filename = "funjit_output.dll";
        // Assumes MinGW (g++) is accessible in system PATH.
        // For MSVC compiler, swap to: "cl /LD /O2 funjit_output.cpp /Fe:funjit_output.dll"
        const std::string compile_cmd = "g++ -shared -O3 -o " + lib_filename + " " + src_filename;
#else
        const std::string lib_filename = "./funjit_output.so";
        // -fPIC (Position Independent Code) is mandatory for shared libraries on POSIX systems
        const std::string compile_cmd = "g++ -shared -fPIC -O3 -o " + lib_filename + " " + src_filename;
#endif

        // 1. Write source file to disk, wrapping it in extern "C"
        std::ofstream out(src_filename);
        if (!out) {
            throw std::runtime_error("JIT Error: Failed to create temporary source file.");
        }
        out << "extern \"C\" {\n" << source_code << "\n}\n";
        out.close();

        // 2. Invoke host compiler via shell subprocess
        int compile_status = std::system(compile_cmd.c_str());
        if (compile_status != 0) {
            std::filesystem::remove(src_filename);
            throw std::runtime_error("JIT Error: Compilation step failed. Is g++ installed and in your PATH?");
        }

        float runtime_result = 0.0f;

        // 3. Load library and fetch function pointer across systems
#ifdef _WIN32
        HMODULE handle = LoadLibraryA(lib_filename.c_str());
        if (!handle) {
            throw std::runtime_error("JIT Error: Failed to load compiled DLL.");
        }

        using JitFuncType = float(*)();
        auto jit_func = reinterpret_cast<JitFuncType>(GetProcAddress(handle, "jit_func"));
        if (!jit_func) {
            FreeLibrary(handle);
            throw std::runtime_error("JIT Error: Could not resolve symbol 'jit_func'.");
        }

        // Run the function
        runtime_result = jit_func();

        // Free resources
        FreeLibrary(handle);
#else
        // POSIX Linker Execution
        void* handle = dlopen(lib_filename.c_str(), RTLD_LAZY);
        if (!handle) {
            throw std::runtime_error("JIT Error: Failed to load .so library: " + std::string(dlerror()));
        }

        // Clear existing errors
        dlerror();

        using JitFuncType = float(*)();
        auto jit_func = reinterpret_cast<JitFuncType>(dlsym(handle, "jit_func"));

        const char* dlsym_error = dlerror();
        if (dlsym_error) {
            dlclose(handle);
            throw std::runtime_error("JIT Error: Could not resolve symbol 'jit_func': " + std::string(dlsym_error));
        }

        // Run the function
        runtime_result = jit_func();

        // Free resources
        dlclose(handle);
#endif

        return runtime_result;
    }
};

} // namespace funjit