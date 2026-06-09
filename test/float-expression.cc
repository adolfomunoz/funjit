#include <iostream>
#include "../funjit.h"

int main() {
    funjit::Float a = 3.0f;
    funjit::Float b = 5.0f;
    funjit::Float s = funjit::substract(b, a) + 1.0f;
    funjit::GeneratorCpp gen;
    std::string generated_code = gen.code(s);
    std::cout << "Generated C++ code:\n" << generated_code << std::endl << std::endl;    
    auto result = funjit::jit(gen, s);
    std::cout << result << std::endl; 
    return 0;
}