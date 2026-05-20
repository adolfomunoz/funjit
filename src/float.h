#pragma once
#include "type.h"
#include "function.h"
#include "bool.h"

namespace funjit {

/**
 * @brief This class represents a float type in our JIT compiler. 
 * 
 * It inherits from the Type class.
 * 
 */
class Float : public Type<Float> {
public:
    using Type<Float>::Type; // Inherit the constructor from Type

    Float(double value) : 
        Type<Float>(std::make_shared<Constant<Float, double>>(value)) {}
    Float(float value) : 
        Type<Float>(std::make_shared<Constant<Float, float>>(value)) {}
    
    std::string generate_type() const override {
        return "float";
    }
};

Function<Float,Float,Float> _plus_(
    std::make_shared<BinaryOp<Float, Float, Float>>("+"));

inline Float operator+(const Float& a, const Float& b) {
    return _plus_(a, b);
}

Function<Float,Float,Float> _minus_(
    std::make_shared<BinaryOp<Float, Float, Float>>("-"));

inline Float operator-(const Float& a, const Float& b) {
    return _minus_(a, b);
}

Function<Float,Float,Float> _mul_(
    std::make_shared<BinaryOp<Float, Float, Float>>("*"));

inline Float operator*(const Float& a, const Float& b) {
    return _mul_(a, b);
}

Function<Float,Float,Float> _div_(
    std::make_shared<BinaryOp<Float, Float, Float>>("/"));

inline Float operator/(const Float& a, const Float& b) {
    return _div_(a, b);
}

Function<Float,Float,Bool> _eq_(
    std::make_shared<BinaryOp<Bool, Float, Float>>("=="));

inline Bool operator==(const Float& a, const Float& b) {
    return _eq_(a, b);  
}

Function<Float,Float,Bool> _neq_(
    std::make_shared<BinaryOp<Bool, Float, Float>>("!="));

inline Bool operator!=(const Float& a, const Float& b) {
    return _neq_(a, b);    
}

Function<Float,Float,Bool> _lt_(
    std::make_shared<BinaryOp<Bool, Float, Float>>("<"));   

inline Bool operator<(const Float& a, const Float& b) {
    return _lt_(a, b);
}

Function<Float,Float,Bool> _gt_(
    std::make_shared<BinaryOp<Bool, Float, Float>>(">"));

inline Bool operator>(const Float& a, const Float& b) {
    return _gt_(a, b);
}

Function<Float,Float,Bool> _leq_(
    std::make_shared<BinaryOp<Bool, Float, Float>>("<="));

inline Bool operator<=(const Float& a, const Float& b) {
    return _leq_(a, b);
}

Function<Float,Float,Bool> _geq_(
    std::make_shared<BinaryOp<Bool, Float, Float>>(">="));

inline Bool operator>=(const Float& a, const Float& b) {
    return _geq_(a, b);
}

} // namespace funjit