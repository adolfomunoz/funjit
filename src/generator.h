#pragma once

#include <string>
#include "type.h"

namespace funjit {
class Generator {
public:
    virtual ~Generator() = default;

    virtual void assignment(const std::string& type, const std::string& var_name, const std::string& expression = "") = 0;
    virtual Generator& block(const std::string& header) { return *this; } // Default no-op block handling
    virtual std::string code(const std::string& expression = "", const std::string& type = "") const = 0;
    virtual void* raw_function_pointer(const std::string& fun_name, const std::string code) const = 0;
    virtual void reset() {}
};


} // namespace funjit