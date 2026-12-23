#pragma once

#include "generator.h"
#include "op.h"
#include <set>
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <stdexcept>
#include <filesystem>
#include <string>
#include <list>
#include <map>
#include <vector>
#include <algorithm>

// Platform-specific headers for dynamic loading
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <dlfcn.h>
#endif

namespace funjit {
class GeneratorCpp : public Generator {

    class Statement {
    public:
        virtual ~Statement() = default;
        virtual std::string code() const = 0;
    };

    class Assignment : public Statement {
        std::string type;
        std::string var_name;
        std::string expression;
    public:
        Assignment(const std::string& type, const std::string& var_name, const std
::string& expression) : type(type), var_name(var_name), expression(expression) {}
        std::string code() const override {
            std::string c;
            if (type.empty()) {
                c+="    " + var_name;
            } else {
                c+="    " + type + " " + var_name;
            }
            if (!expression.empty()) {
                c+=" = " + expression;
                #ifdef FUNJIT_DEBUG
                c+="; std::cerr<< ;\n\"" + var_name + " = \" << " + var_name + " << std::endl";
                #endif
            }
            c+=";\n";
            return c;
        }
    };

    class Block : public Statement {
        std::unique_ptr<GeneratorCpp> block;
    public:
        Block(std::unique_ptr<GeneratorCpp> block) : block(std::move(block)) {}
        std::string code() const override {
            return block->code();
        }
        GeneratorCpp& generator() { return *block; }
    };

    std::string header;
    GeneratorCpp* parent = nullptr; // For future block handling
    std::list<std::unique_ptr<Statement>> statements;
    std::set<std::string> declaredVariables;
    std::size_t next_temporary = 0;

    // All blocks in a generated function share the root's temporary names.
    std::string fresh_temporary() {
        if (parent) return parent->fresh_temporary();
        return "tmp_" + std::to_string(next_temporary++);
    }


    bool first_jit_call = true;
    #ifdef _WIN32  
    mutable HMODULE handle = nullptr; // Windows handle for DLL
    #else
    mutable void* handle = nullptr; // POSIX handle for .so
    #endif
public:
    void reset() override {
        statements.clear();
        declaredVariables.clear();
        next_temporary = 0;
    }

    GeneratorCpp(const std::string& header = "funjit",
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

    std::string current_expression;



public:
    void assignment(const std::string& type, const std::string& var_name, const std::string& expression = "") {
        if (!type.empty()) {
            if (!is_declared(var_name)) {
                if (expression.empty()) {
                    statements.push_back(std::make_unique<Assignment>(type, var_name, ""));
                } else {
                    statements.push_back(std::make_unique<Assignment>(type, var_name, expression));
                }
                declaredVariables.insert(var_name);
            }
        } else { // If type is empty we assume a prior declaration.
            if (!expression.empty()) {
                statements.push_back(std::make_unique<Assignment>("", var_name, expression));
            }
        }
    }

    unsigned int indentation_level() const {
        unsigned int level = 0;
        const GeneratorCpp* current = this;
        while (current->parent) {
            level++;
            current = current->parent;
        }
        return level;
    }

    std::string indent() const {
        return std::string(indentation_level() * 4, ' ');
    }


    std::string code() const {
        std::stringstream sstr;
        sstr << indent() << header << " {\n";
        for (const auto& statement : statements) {
            sstr << indent() << statement->code();
        }
        sstr << indent() << "}\n";
        return sstr.str();
    }

private:
    const std::map<std::string, std::string> type_mappings = {
        {"Float", native<Float>::type_name()},
        {"Bool", native<Bool>::type_name()},
        {"Integer", native<Integer>::type_name()}
    };

    std::string parameter_declaration(const Signature& sig, const std::string& name) const {
        if (sig.parameters.empty()) return map_type(sig.name) + (name.empty() ? "" : " " + name);
        std::string declaration = map_type(sig.result) + " (*" + name + ")(";
        for (std::size_t i = 0; i < sig.parameters.size(); ++i) {
            if (i) declaration += ", ";
            declaration += parameter_declaration(sig.parameters[i], "");
        }
        return declaration + ")";
    }
    std::string map_type(const std::string& funjit_type) const {
        auto it = type_mappings.find(funjit_type);
        if (it != type_mappings.end()) {
            return it->second;
        }
        return funjit_type; // Default to the original type name if no mapping is found
    }

public:
    std::string code(const Generable& gen) override {
        std::stringstream sstr;
        reset(); // Clear any previous state
        const auto sig = gen.signature();
        std::vector<Symbol> native_args;
        native_args.reserve(sig.parameters.size());
        std::vector<const Generable*> arg_ptrs;
        sstr << indent() << map_type(sig.result) << " " << header << "(";
        for (std::size_t i = 0; i < sig.parameters.size(); ++i) {
            const auto name = "p_" + std::to_string(i);
            if (i) sstr << ", ";
            sstr << parameter_declaration(sig.parameters[i], name);
            native_args.emplace_back(name, sig.parameters[i]);
            arg_ptrs.push_back(&native_args.back());
        }
        sstr << ") {\n";
        std::string current_expression = gen.get_op()->accept(*this, arg_ptrs, {});
        for (const auto& statement : statements) {
            sstr << indent() << statement->code();
        }
        if (!current_expression.empty()) {
            sstr << indent() << "    return " << current_expression << ";\n" << indent() << "}";
        } else {
            sstr << indent() << "}\n";
        }
        return sstr.str();
    }

    GeneratorCpp& block(const std::string& header) {
        statements.push_back(std::make_unique<Block>(std::make_unique<GeneratorCpp>(header, this)));
        return dynamic_cast<Block*>(statements.back().get())->generator();
    }

    std::string generate(const Generable& gen, const GeneticTypeMapping& mapping) {
        if (gen.get_op()->is_simple() || (gen.get_op().use_count() <= 1)) {
//            std::cerr<<"generate simple "<<gen.type()<<" "<<gen.get_op()->id()<<" "<<gen.get_op().use_count()<<std::endl;
            return gen.generate(*this, mapping);
        } else {
            std::string result_var = "v_" + std::to_string(gen.get_op()->id());
//            std::cerr<<"generate cached "<<gen.type()<<" "<<gen.get_op()->id()<<" "<<gen.get_op().use_count()<<std::endl;
            assignment(map_type(gen.type(mapping)), result_var, gen.generate(*this, mapping));
            return result_var;
        }
    }

    std::string visit(const BinaryOp& op, const std::vector<const Generable*>& args, const GeneticTypeMapping& mapping) override {
        return "(" + generate(*args[0], mapping) + " " + op.operation() + " " + generate(*args[1], mapping) + ")";
    }

    std::string visit(const PrimitiveFunction& op, const std::vector<const Generable*>& args, const GeneticTypeMapping& mapping) override {
        std::string current_expression = op.function_name() + "(";
        for (const auto& arg : args) {
            current_expression += generate(*arg, mapping) + ", ";
        }
        if (!args.empty()) {
            current_expression.pop_back(); // Remove the last space
            current_expression.pop_back(); // Remove the last comma
        }
        current_expression += ")";
        return current_expression;
    }

    std::string visit(const IfThenElse&, const std::vector<const Generable*>& args, const GeneticTypeMapping& mapping) override {
        if (args[1]->get_op()->is_simple() && args[2]->get_op()->is_simple()) {
            // If the condition is simple, we can generate a straightforward ternary expression
            return "(" + generate(*args[0], mapping) + " ? " + generate(*args[1], mapping) + " : " + generate(*args[2], mapping) + ")";
        } else { //If either branch is complex, we use an if with temporal variables to ensure the condition is only evaluated once and the branches are only evaluated when needed.
            const auto result_var = fresh_temporary();
            this->assignment(map_type(args[1]->type(mapping)), result_var);
            auto& true_block = this->block("if (" + generate(*args[0], mapping) + ")");
            true_block.assignment("",result_var, true_block.generate(*args[1], mapping));
            auto& false_block = this->block("else");
            false_block.assignment("",result_var, false_block.generate(*args[2], mapping));
            return result_var;
        }    
    }

    std::string visit(const Until&, const std::vector<const Generable*>& args, const GeneticTypeMapping& mapping) override {
        const auto result_var = fresh_temporary();
        const auto condition_var = fresh_temporary();
        Symbol symbol(result_var, args[2]->type(mapping));
        this->assignment(map_type(symbol.type()), result_var, generate(*args[2], mapping));
        this->assignment("bool", condition_var, args[0]->get_op()->accept(*this, { &symbol }, mapping));
        auto& loop_block = this->block("while (!" + condition_var + ")");
        loop_block.assignment("", result_var, args[1]->get_op()->accept(loop_block, { &symbol }, mapping));
        loop_block.assignment("", condition_var, args[0]->get_op()->accept(loop_block, { &symbol }, mapping));
        return result_var;
    }

    std::string visit(const Constant& op, const std::vector<const Generable*>& args, const GeneticTypeMapping& mapping) override {
        return op.value();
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
        #ifdef FUNJIT_DEBUG
        out << "#include <iostream>\n";
        #endif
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

} // namespace funjit
