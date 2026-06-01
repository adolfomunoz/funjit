#pragma once

#include "bool.h"
#include "generic.h"

namespace funjit {

class IfThenElse : public FunctionImpl {
public:
    IfThenElse() = default;
    virtual ~IfThenElse() = default;
    virtual std::string generate(Generator& gen, const std::vector<const Generable*>& args) const override {
        if (args.size() != 3) {
            throw std::invalid_argument("IfThenElse requires exactly three arguments");
        }
        if (args[1]->get_impl()->is_simple() && args[2]->get_impl()->is_simple()) {
            // If the condition is simple, we can generate a straightforward ternary expression
            return "(" + args[0]->generate(gen) + " ? " + args[1]->generate(gen) + " : " + args[2]->generate(gen) + ")";
        } else { //If either branch is complex, we use an if with temporal variables to ensure the condition is only evaluated once and the branches are only evaluated when needed.
            std::string result_var = "v_" + std::to_string(this->id());
            gen.assignment(args[1]->type(), result_var);
            auto& true_block = gen.block("if (" + args[0]->generate(gen) + ")");
            true_block.assignment("",result_var, args[1]->generate(true_block));
            auto& false_block = gen.block("else");
            false_block.assignment("",result_var, args[2]->generate(false_block));
            return result_var;
        }
    }
};

// Ifthenelse function: takes a condition, a true branch, and a false branch, and generates code that evaluates the condition and returns either the true branch or the false branch accordingly.
Function<Bool, generic::a, generic::a, generic::a> ifthenelse(std::make_shared<IfThenElse>());

} // namespace funjit