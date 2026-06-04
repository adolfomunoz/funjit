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
    std::shared_ptr<Op> op;
public:
    template<typename T>
    Generic(const Type<T>& t) : type_name(t.type()), op(t.get_op()) {}
    Generic(std::shared_ptr<Op> op) : type_name("generic"), op(op) {} 
    const std::shared_ptr<Op>& get_op() const override { return op; } 
    std::string type() const override { return type_name; }
    std::string generate(Generator& gen) const override {
        return op->accept(gen, {});
    }
};

#define GENERIC_TYPE(name) \
    class name : public Generic { \
    public: \
        using funjit::Generic::Generic; \
        static std::string generic_name() { return #name; } \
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