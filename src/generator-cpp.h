#pragma once

#include "generator.h"
#include <set>
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <stdexcept>
#include <filesystem>
#include <string>

// Platform-specific headers for dynamic loading
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <dlfcn.h>
#endif

namespace funjit {
class GeneratorCpp : public Generator {
    std::string assignments;
    std::set<std::string> declaredVariables;
public:
    virtual void assignment(const std::string& type, const std::string& var_name, 
        const std::string& expression) override {
        if (declaredVariables.find(var_name) == declaredVariables.end()) {
            assignments += "    " + type + " " + var_name + " = " + expression + ";\n";
            declaredVariables.insert(var_name);
        }
    }
    virtual std::string code(const std::string& type, const std::string& expression) const override {
        return type +" jit_func() {\n" + assignments + "    return " + expression + ";\n}";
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
            cleanup_files(src_filename, lib_filename);
            throw std::runtime_error("JIT Error: Failed to load compiled DLL.");
        }

        using JitFuncType = float(*)();
        auto jit_func = reinterpret_cast<JitFuncType>(GetProcAddress(handle, "jit_func"));
        if (!jit_func) {
            FreeLibrary(handle);
            cleanup_files(src_filename, lib_filename);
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
            cleanup_files(src_filename, lib_filename);
            throw std::runtime_error("JIT Error: Failed to load .so library: " + std::string(dlerror()));
        }

        // Clear existing errors
        dlerror();

        using JitFuncType = float(*)();
        auto jit_func = reinterpret_cast<JitFuncType>(dlsym(handle, "jit_func"));

        const char* dlsym_error = dlerror();
        if (dlsym_error) {
            dlclose(handle);
            cleanup_files(src_filename, lib_filename);
            throw std::runtime_error("JIT Error: Could not resolve symbol 'jit_func': " + std::string(dlsym_error));
        }

        // Run the function
        runtime_result = jit_func();

        // Free resources
        dlclose(handle);
#endif

        // 4. Cleanup disk workspace
        cleanup_files(src_filename, lib_filename);

        return runtime_result;
    }

private:
    static void cleanup_files(const std::string& src, const std::string& lib) {
        std::filesystem::remove(src);
        std::filesystem::remove(lib);
#ifdef _WIN32
        // Clean up optional MSVC sidecar artifacts if you use 'cl' compiler later
        std::filesystem::remove("funjit_output.obj");
        std::filesystem::remove("funjit_output.exp");
        std::filesystem::remove("funjit_output.lib");
#endif
    }
};

} // namespace funjit