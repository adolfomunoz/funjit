#pragma once

#include "op.h"
#include <concepts>

namespace funjit {
/** 
 * @brief This type is used to mark all generic types through inheritance so that
 * the concept that checks is easier to implement.
 */
class Generic : public Generable {
    std::string type_name;
    const std::shared_ptr<Op> op;
public:
    Generic(const Generic&) = default;
    Generic& operator=(const Generic&) = delete;

    template<typename T>
    Generic(const Type<T>& t) : type_name(t.type()), op(t.get_op()) {}
    Generic(std::shared_ptr<Op> op) : type_name("generic"), op(op) {} 
    const std::shared_ptr<Op>& get_op() const override { return op; } 
    virtual std::string variable_name() const { return {}; }
    std::string type(const GeneticTypeMapping& mapping = {}) const override {
        if (type_name != "generic") return type_name;
        auto it = mapping.find(variable_name());
        return it == mapping.end() ? type_name : it->second;
    }
    std::string generate(Generator& gen, const GeneticTypeMapping& mapping) const override {
        return op->accept(gen, {}, mapping);
    }
};

#define GENERIC_TYPE(name) \
    class name : public Generic { \
    public: \
        using funjit::Generic::Generic; \
        static std::string generic_name() { return #name; } \
        std::string variable_name() const override { return generic_name(); } \
    };
    

namespace generic {
    GENERIC_TYPE(a)
    GENERIC_TYPE(b)
    GENERIC_TYPE(c)
    GENERIC_TYPE(d)
    GENERIC_TYPE(e)
    GENERIC_TYPE(f)
    GENERIC_TYPE(g)
    GENERIC_TYPE(h)
    GENERIC_TYPE(i)
    GENERIC_TYPE(j)
}




} // namespace funjit
