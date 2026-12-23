#pragma once

#include "bool.h"
#include "generic.h"

namespace funjit {

class IfThenElse : public Op {
public:
    IfThenElse() = default;
    virtual ~IfThenElse() = default;
    std::string accept(Generator& gen, const std::vector<const Generable*>& args, const GeneticTypeMapping& mapping) const override {
        if (args.size() != 3) {
            throw std::invalid_argument("IfThenElse requires exactly three arguments");
        }
        return gen.visit(*this, args, mapping);
    }
};

// Ifthenelse function: takes a condition, a true branch, and a false branch, and generates code that evaluates the condition and returns either the true branch or the false branch accordingly.
Function<Bool, generic::a, generic::a, generic::a> ifthenelse(std::make_shared<IfThenElse>());

} // namespace funjit