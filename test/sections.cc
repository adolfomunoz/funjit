#include <iostream>
#include "../funjit.h"

using namespace funjit;
int main() {  
//    Function<Float, Float> f = (_ + 1.0f);
//    Function<Float, Float> f = [] (const Float& x) { return (2.0f*x + 1.0f); };
    GeneratorCpp gen;
//    std::cerr<<"f.get_op().use_count() "<<f.get_op().use_count()<<std::endl;
    std::string generated_code = gen.code(_ + 1.0f);
    std::cout << "Generated C++ code:\n" << generated_code << std::endl << std::endl;    
    auto f_jit = funjit::jit(gen, _ + 1.0f);
    std::cout << f_jit(1.0f) << std::endl; 
    return 0;
}