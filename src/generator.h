#pragma once

#include <string>

namespace funjit {
class Generator {
public:
    virtual ~Generator() = default;

    virtual void assignment(const std::string& type, const std::string& var_name, const std::string& expression) = 0;
    virtual std::string code(const std::string& type, const std::string& expression) const = 0;
};

template<typename T>
std::string generate(Generator& gen, const T& value) {
    return gen.code(value.type(), value.generate(gen));
}

} // namespace funjit