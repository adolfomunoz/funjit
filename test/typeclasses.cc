#include <iostream>
#include "../funjit.h"

using namespace funjit;
int main() {
    Float a = 3.0f;
    Float b = 5.0f;
    Bool eq_result = (a == b);
    Bool neq_result = (a != b);
    Float max_result = (funjit::max(a, b));

    funjit::GeneratorCpp gen;
    std::string code = gen.code(eq_result);
    std::cout << "Generated code for a == b: \n" << code << std::endl;

    code = gen.code(neq_result);
    std::cout << "Generated code for a != b: \n" << code << std::endl;

    code = gen.code(max_result);
    std::cout << "Generated code for max(a, b): \n" << code << std::endl;
    return 0;
}