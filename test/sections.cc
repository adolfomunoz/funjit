#include <iostream>
#include "../funjit.h"

using namespace funjit;
int main() {  
    Function<Float, Float> f = (_ + 1.0f) * (2.0f * _);
    GeneratorCpp gen;
    std::string generated_code = gen.code(f);
    std::cout << "Generated C++ code:\n" << generated_code << std::endl << std::endl;    
    auto f_jit = funjit::jit(gen, f);
    std::cout << f_jit(1.0f) << std::endl; 
    return 0;
}