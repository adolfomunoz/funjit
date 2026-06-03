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
        Type<Bool>(std::make_shared<Constant>(value?std::string("true"):std::string("false"))) {}
};

Function<Bool,Bool,Bool> _and_(
    std::make_shared<BinaryOp>("&&"));

inline Bool operator&&(const Bool& a, const Bool& b) {
    return _and_(a, b);
}

Function<Bool,Bool,Bool> _or_(
    std::make_shared<BinaryOp>("||"));

inline Bool operator||(const Bool& a, const Bool& b) {
    return _or_(a, b);  
}

// Logical NOT
Function<Bool, Bool> _not_(std::make_shared<PrimitiveFunction>("!"));

inline Bool operator!(const Bool& a) {
    return _not_(a);
}

/**
 * @brief Specialization of the native type traits for our Bool type.
 */
template<>
struct native<Bool> {
    using type = bool;
    static const char* type_name() { return "bool"; }
};


} // namespace funjit