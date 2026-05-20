#pragma once
#include "type.h"
#include "function.h"

namespace funjit {

/**
 * @brief This class represents a boolean type in our JIT compiler. 
 * 
 * It inherits from the Type class.
 * 
 */
class Bool : public Type<Bool> {
public:
    using Type<Bool>::Type; // Inherit the constructor from Type

    Bool(bool value) : 
        Type<Bool>(std::make_shared<Constant<Bool, bool>>(value)) {}
    
    std::string generate_type() const override {
        return "bool";
    }
};

Function<Bool,Bool,Bool> _and_(
    std::make_shared<BinaryOp<Bool, Bool, Bool>>("&&"));

inline Bool operator&&(const Bool& a, const Bool& b) {
    return _and_(a, b);
}

Function<Bool,Bool,Bool> _or_(
    std::make_shared<BinaryOp<Bool, Bool, Bool>>("||"));

inline Bool operator||(const Bool& a, const Bool& b) {
    return _or_(a, b);  
}

} // namespace funjit