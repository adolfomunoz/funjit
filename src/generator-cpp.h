#pragma once

#include "generator.h"
#include <set>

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

} // namespace funjit