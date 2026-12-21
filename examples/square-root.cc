#include <iostream>
#include "../funjit.h"

using namespace funjit;
/**
 * @brief This example shows how to use funjit to calculate an approximation of the square root of a number
 */
int main() {
    Function<Float, Float> abs = [](Float x) -> Float { return ifthenelse(x < 0.0f, negate(x), x); };
    Function<Float, Float, Bool> is_close = [&abs](Float target, Float guess) -> Bool { 
        return abs(guess*guess - target) < 0.00001f; 
    };
    Function<Float, Float, Float> improve = [](Float target, Float guess) -> Float { 
        return (guess + target/guess) * 0.5f; 
    };
    Function<Float, Float> sqrt_approx = [&is_close, &improve](Float target) -> Float {
        return until(is_close(target), improve(target), target/2.0f);
    };

    funjit::GeneratorCpp gen;
    std::string generated_code = gen.code(sqrt_approx);
    std::cout << "Generated C++ code:\n" << generated_code << std::endl << std::endl;    
    auto f = funjit::jit(gen, sqrt_approx);
    for (float x = 0.0f; x <= 10.0f; x += 1.0f) {
        std::cout << "sqrt(" << x*x << ") = " << f(x*x) << std::endl;
    }
    return 0;
}