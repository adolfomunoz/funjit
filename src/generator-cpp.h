#pragma once

#include "generator.h"
#include "op.h"
#include <set>
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <stdexcept>
#include <filesystem>
#include <random>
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

    // Keep the first use in statement order until we know whether it is shared.
    struct Expression : Statement {
        std::string type, name, value;
        bool shared = false;

        std::string code() const override {
            if (!shared) return {};
            return "    " + type + " " + name + " = " + value + ";\n";
        }
    };

    std::map<unsigned long, Expression*> expressions;
    bool building_function = false;

    bool defer_expressions() const {
        return building_function || (parent && parent->defer_expressions());
    }

    // Visitors compose strings, so use delimited references internally until
    // all uses in this block are known. Child block headers belong to the parent.
    std::string render(const std::string& source) const {
        std::string result;
        std::size_t start = 0;
        for (auto pos = source.find('\x1f'); pos != std::string::npos;
             pos = source.find('\x1f', start)) {
            result.append(source, start, pos - start);
            const auto end = source.find('\x1f', pos + 1);
            const auto& expr = *expressions.at(std::stoul(source.substr(pos + 1, end - pos - 1)));
            result += expr.shared ? expr.name : render(expr.value);
            start = end + 1;
        }
        return result.append(source, start);
    }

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


    struct Module {
        std::filesystem::path directory;
#ifdef _WIN32
        HMODULE handle = nullptr;
#else
        void* handle = nullptr;
#endif

        Module() {
            // Reserve the directory atomically, including across processes.
            const auto root = std::filesystem::current_path();
            std::random_device random;
            for (int attempt = 0; attempt < 64; ++attempt) {
                directory = root / ("funjit-" + std::to_string(random()));
                if (std::filesystem::create_directory(directory)) return;
            }
            throw std::runtime_error("JIT Error: Cannot reserve a module directory.");
        }
        Module(const Module&) = delete;
        Module& operator=(const Module&) = delete;

        ~Module() {
#ifdef _WIN32
            if (handle) FreeLibrary(handle);
#else
            if (handle) dlclose(handle);
#endif
            std::error_code ignored;
            std::filesystem::remove_all(directory, ignored);
        }
    };

    // Keep published functions callable across reset() and later compilations.
    mutable std::vector<std::unique_ptr<Module>> modules;
public:
    void reset() override {
        expressions.clear();
        statements.clear();
        declaredVariables.clear();
        next_temporary = 0;
    }

    GeneratorCpp(const std::string& header = "funjit",
        GeneratorCpp* parent = nullptr
    ) : header(header), parent(parent) {}

    ~GeneratorCpp() override = default;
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
            if (auto line = statement->code(); !line.empty()) sstr << indent() << render(line);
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
        // Only a complete function has a final rendering pass. Direct calls
        // to generate() must return usable C++ fragments immediately.
        struct FunctionScope {
            bool& active;
            explicit FunctionScope(bool& flag) : active(flag) { active = true; }
            ~FunctionScope() { active = false; }
        } scope(building_function);
        std::string current_expression = gen.get_op()->accept(*this, arg_ptrs, {});
        for (const auto& statement : statements) {
            if (auto line = statement->code(); !line.empty()) sstr << indent() << render(line);
        }
        if (!current_expression.empty()) {
            sstr << indent() << "    return " << render(current_expression) << ";\n" << indent() << "}";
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
        if (gen.get_op()->is_simple() || !defer_expressions()) return gen.generate(*this, mapping);

        const auto id = gen.get_op()->id();
        if (auto it = expressions.find(id); it != expressions.end()) {
            it->second->shared = true;
        } else {
            auto expr = std::make_unique<Expression>();
            expr->value = gen.generate(*this, mapping);
            expr->type = map_type(gen.type(mapping));
            expr->name = "v_" + std::to_string(id);
            expressions.emplace(id, expr.get());
            statements.push_back(std::move(expr));
        }
        return "\x1f" + std::to_string(id) + "\x1f";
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


    void* raw_function_pointer(const std::string& fun_name, const std::string source_code) const override {
        auto module = std::make_unique<Module>();
        // Pass only generated relative paths to the shell, even when the
        // working directory contains spaces or shell metacharacters.
        const auto dir = module->directory.filename().string() + "/";
        const auto src_filename = dir + "module.cpp";
#ifdef _WIN32
        const std::string library = "module.dll";
        const std::string flags = "-shared -O3";
#else
        const std::string library = "module.so";
        const std::string flags = "-shared -fPIC -O3";
#endif
        const auto lib_path = module->directory / library;
        const auto compile_cmd = "g++ " + flags + " -o " + dir + library + " " + src_filename;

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
        if (!out) throw std::runtime_error("JIT Error: Cannot write module source.");

        // 2. Invoke host compiler via shell subprocess
        int compile_status = std::system(compile_cmd.c_str());
        if (compile_status != 0) {
            throw std::runtime_error("JIT Error: Compilation step failed. Is g++ installed and in your PATH?");
        }

        // Publish only after loading and symbol lookup both succeed.
#ifdef _WIN32
        module->handle = LoadLibraryW(lib_path.c_str());
        if (!module->handle) throw std::runtime_error("JIT Error: Cannot load DLL.");
        auto jit_func = reinterpret_cast<void*>(GetProcAddress(module->handle, fun_name.c_str()));
#else
        module->handle = dlopen(lib_path.c_str(), RTLD_NOW | RTLD_LOCAL);
        if (!module->handle) throw std::runtime_error(std::string("JIT Error: ") + dlerror());
        void* jit_func = dlsym(module->handle, fun_name.c_str());
#endif
        if (!jit_func) throw std::runtime_error("JIT Error: Cannot resolve symbol '" + fun_name + "'.");
        modules.push_back(std::move(module));
        return jit_func;
    }  
};

} // namespace funjit
