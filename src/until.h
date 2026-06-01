#pragma once

#include "bool.h"
#include "generic.h"

namespace funjit {

class Until : public FunctionImpl {
    std::string op;
public:
    Until() = default;
    virtual ~Until() = default;
    virtual std::string generate(Generator& gen, const std::vector<const Generable*>& args) const override {
        if (args.size() != 3) {
            throw std::invalid_argument("Until requires exactly three arguments");
        }
        std::string result_var = "v_" + std::to_string(this->id());
        std::string condition_var = "c_" + std::to_string(this->id());
        Symbol symbol(result_var);
        gen.assignment(args[2]->type(), result_var, args[2]->generate(gen));
        gen.assignment("bool", condition_var, args[0]->get_impl()->generate(gen, { &symbol }));
        auto& loop_block = gen.block("while (" + condition_var + ")");
        loop_block.assignment("", result_var, args[1]->get_impl()->generate(loop_block, { &symbol }));
        loop_block.assignment("", condition_var, args[0]->get_impl()->generate(loop_block, { &symbol }));
        return result_var;
    }
};

// applies a function which is passed as the second argument to the third argument and it comapares the result with the condition, if the condition evaluates to True, it prints the result, if not, it passes the result to the finction and repeats the cycle as long as the condition is matched 
Function<Function<generic::a,Bool>, Function<generic::a, generic::a>, generic::a, generic::a> until(std::make_shared<Until>());


} // namespace funjit