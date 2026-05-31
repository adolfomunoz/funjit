#include <iostream>
#include "../funjit.h"

int main() {
    funjit::Float a = 3.0f;
    funjit::Float b = 5.0f;
    funjit::Function<funjit::Float, funjit::Float> sqr = [](funjit::Float x) -> funjit::Float { return x * x; };
    funjit::Function<funjit::Float, funjit::Float, funjit::Float> cat2 = 
        [&sqr](funjit::Float h, funjit::Float c) -> funjit::Float { return sqr(h) - sqr(c); };
    
    funjit::Float s = funjit::ifthenelse(a<b, cat2(b+1.0f,a), cat2(a+1.0f, b));

    funjit::GeneratorCpp gen;
    std::string generated_code = funjit::code(gen, s);
    std::cout << "Generated C++ code:\n" << generated_code << std::endl << std::endl;    
    auto result = funjit::jit(gen, s);
    std::cout << result << std::endl; 
    return 0;
}