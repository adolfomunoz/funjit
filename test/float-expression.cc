#include <iostream>
#include "../funjit.h"

int main() {
    funjit::Float a = 3.0f;
    funjit::Float b = 4.0f;
    funjit::Function<funjit::Float, funjit::Float> sqr = [](funjit::Float x) -> funjit::Float { return x * x; };

    funjit::Float c = sqr(a+3.0f) + sqr(b);

    funjit::GeneratorCpp gen;
    std::string generated_code = funjit::code(gen, c);
    std::cout << "Generated C++ code:\n" << generated_code << std::endl << std::endl;    
    auto result = funjit::jit(gen, c);
    std::cout << result << std::endl; 
    return 0;
}