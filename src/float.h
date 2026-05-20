#pragma once
#include "type.h"

/**
 * @brief This class represents a float type in our JIT compiler. 
 * 
 * It inherits from the Type class.
 * 
 */
class Float : public Type<Float> {
public:
    Float(double value) : 
        Type<Float>(std::make_shared<Constant<Float, double>>(value)) {}
    Float(float value) : 
        Type<Float>(std::make_shared<Constant<Float, float>>(value)) {}
    
    std::string generate_type() const override {
        return "float";
    }
};
