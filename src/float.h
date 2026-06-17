#pragma once
#include "type.h"
#include "function.h"
#include "bool.h"
#include "eq.h"
#include "ord.h"
#include "num.h"
#include "real.h"

namespace funjit {


/**
 * @brief This class represents a float type in our JIT compiler. 
 * 
 * It inherits from the Type class.
 * 
 */
class Float : public Type<Float>, public InstanceEq<Float>, public InstanceOrd<Float>, public InstanceNum<Float>, public InstanceReal<Float> {
public:
    using Type<Float>::Type; // Inherit the constructor from Type

    Float(double value) : 
        Type<Float>(std::make_shared<Constant>(std::to_string(value))) {}
    Float(float value) : 
        Type<Float>(std::make_shared<Constant>(std::to_string(value))) {}

private:
    static Function<Float,Float,Bool> _eq_;
    static Function<Float,Float,Bool> _lt_;
    static Function<Float,Float> _negate_;
    static Function<Float,Float,Float> _plus_;
    static Function<Float,Float,Float> _minus_;
    static Function<Float,Float,Float> _mul_;
    static Function<Float,Float,Float> _div_;
public:
    Bool operator==(const Float& that) const {
        return _eq_(*this, that);
    }
    Bool operator<(const Float& that) const {
        return _lt_(*this, that);
    }
    Float operator-() const {
        return _negate_(*this);
    }
    Float operator+(const Float& that) const {
        return _plus_(*this, that);
    }
    Float operator-(const Float& that) const {
        return _minus_(*this, that);
    }
    Float operator*(const Float& that) const {
        return _mul_(*this, that);
    }
    Float operator/(const Float& that) const {
        return _div_(*this, that);
    }
};

Function<Float,Float,Bool> Float::_eq_(
    std::make_shared<BinaryOp>("=="));
Function<Float,Float,Bool> Float::_lt_(
    std::make_shared<BinaryOp>("<"));
Function<Float,Float> Float::_negate_(
    std::make_shared<PrimitiveFunction>("-"));
Function<Float,Float,Float> Float::_plus_(
    std::make_shared<BinaryOp>("+"));
Function<Float,Float,Float> Float::_minus_(
    std::make_shared<BinaryOp>("-"));
Function<Float,Float,Float> Float::_mul_(
    std::make_shared<BinaryOp>("*"));
Function<Float,Float,Float> Float::_div_(
    std::make_shared<BinaryOp>("/"));


} // namespace funjit