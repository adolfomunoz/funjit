#pragma once

#include <map>
#include <string>
#include <vector>

namespace funjit {

using GeneticTypeMapping = std::map<std::string, std::string>;

class Generable;
class BinaryOp;
class PrimitiveFunction;
class IfThenElse;
class Until;
class Constant;

class Generator {
public:
    virtual ~Generator() = default;

    virtual std::string visit(const BinaryOp& op, const std::vector<const Generable*>& args, const GeneticTypeMapping& mapping) = 0;
    virtual std::string visit(const PrimitiveFunction& op, const std::vector<const Generable*>& args, const GeneticTypeMapping& mapping) = 0;
    virtual std::string visit(const IfThenElse& op, const std::vector<const Generable*>& args, const GeneticTypeMapping& mapping) = 0;
    virtual std::string visit(const Until& op, const std::vector<const Generable*>& args, const GeneticTypeMapping& mapping) = 0;
    virtual std::string visit(const Constant& op, const std::vector<const Generable*>& args, const GeneticTypeMapping& mapping) = 0;
    virtual std::string code(const Generable& gen) = 0;
    virtual void* raw_function_pointer(const std::string& fun_name, const std::string code) const = 0;
    virtual void reset() {}
};

} // namespace funjit