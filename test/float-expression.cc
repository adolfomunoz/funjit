#include <iostream>
#include "../funjit.h"

int main() {
    funjit::Float a = 3.0f;
    funjit::Float b = 4.0f;
    funjit::Function<funjit::Float, funjit::Float> sqr = [](funjit::Float x) -> funjit::Float { return x * x; };
    auto f = funjit::constant(a);

    funjit::Function<funjit::Float, funjit::Float, funjit::Float> hypot2 = 
        [](funjit::Float x, funjit::Float y) -> funjit::Float { 
            return x * x + y * y; 
        };
    
    std::cout<< "hypot2 type: " << funjit::type_of(hypot2).name() << std::endl;
    auto h2 = funjit::flip(hypot2);
    std::cout<< "flip type: " << funjit::type_of(funjit::flip).name() << std::endl;
    std::cout<< "flip(hypot2) type: " << funjit::type_of(h2).name() << std::endl;
    funjit::Float c = funjit::id(sqr(a+3.0f) + (hypot2(1.0)*sqr)(b));

    std::cout<< "id type:" << funjit::type_of(funjit::id).name() << std::endl;
    std::cout<< "id(a) type: " << funjit::type_of(funjit::id(a)).name() << std::endl;

    funjit::GeneratorCpp gen;
    std::string generated_code = funjit::code(gen, f(c));
    std::cout << "Generated C++ code:\n" << generated_code << std::endl << std::endl;    
    auto result = funjit::jit(gen, f(c));
    std::cout << result << std::endl; 
    return 0;
}