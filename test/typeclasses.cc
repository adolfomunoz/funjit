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

    // Num typeclass
    Float sub_result = funjit::substract(a, b);
    code = gen.code(sub_result);
    std::cout << "Generated code for substract(a, b): \n" << code << std::endl;

    Float neg_result = funjit::negate(a);
    code = gen.code(neg_result);
    std::cout << "Generated code for negate(a): \n" << code << std::endl;

    // Real typeclass
    Float abs_result = funjit::abs(a);
    code = gen.code(abs_result);
    std::cout << "Generated code for abs(a): \n" << code << std::endl;

    return 0;
}