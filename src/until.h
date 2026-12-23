#pragma once

#include "bool.h"
#include "generic.h"

namespace funjit {

class Until : public Op {
public:
    Until() = default;
    virtual ~Until() = default;
    std::string accept(Generator& gen, const std::vector<const Generable*>& args, const GeneticTypeMapping& mapping) const override {
        if (args.size() != 3) {
            throw std::invalid_argument("Until requires exactly three arguments");
        }
        return gen.visit(*this, args, mapping);
    }
};

// applies a function which is passed as the second argument to the third argument and it comapares the result with the condition, if the condition evaluates to True, it prints the result, if not, it passes the result to the finction and repeats the cycle as long as the condition is matched 
Function<Function<generic::a,Bool>, Function<generic::a, generic::a>, generic::a, generic::a> until(std::make_shared<Until>());


} // namespace funjit