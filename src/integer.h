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
 * @brief This class represents an integer type in our JIT compiler. 
 * 
 * It inherits from the Type class.
 * 
 */
class Integer : public Type<Integer>, public InstanceEq<Integer>, public InstanceOrd<Integer>, public InstanceNum<Integer>, public InstanceReal<Integer> {
public:
    using Type<Integer>::Type; // Inherit the constructor from Type

    Integer(int value) : 
        Type<Integer>(std::make_shared<Constant>(std::to_string(value))) {}
   

private:
    static Function<Integer,Integer,Bool> _eq_;
    static Function<Integer,Integer,Bool> _lt_;
public:
    Bool operator==(const Integer& that) const {
        return _eq_(*this, that);
    }
    Bool operator<(const Integer& that) const {
        return _lt_(*this, that);
    }
    Integer operator-() const;
};

Function<Integer,Integer,Bool> Integer::_eq_(
    std::make_shared<BinaryOp>("=="));
Function<Integer,Integer,Bool> Integer::_lt_(
    std::make_shared<BinaryOp>("<"));

Function<Integer,Integer> _negate_(
    std::make_shared<PrimitiveFunction>("-"));

inline Integer Integer::operator-() const {
    return _negate_(*this);
}

Function<Integer,Integer,Integer> _plus_(
    std::make_shared<BinaryOp>("+"));

inline Integer operator+(const Integer& a, const Integer& b) {
    return _plus_(a, b);
}

Function<Integer,Integer,Integer> _minus_(
    std::make_shared<BinaryOp>("-"));

inline Integer operator-(const Integer& a, const Integer& b) {
    return _minus_(a, b);
}

Function<Integer,Integer,Integer> _mul_(
    std::make_shared<BinaryOp>("*"));

inline Integer operator*(const Integer& a, const Integer& b) {
    return _mul_(a, b);
}

Function<Integer,Integer,Integer> div(
    std::make_shared<BinaryOp>("/"));


Function<Integer,Integer,Integer> mod(
    std::make_shared<BinaryOp>("%"));

} // namespace funjit