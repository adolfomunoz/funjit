#include <iostream>
#include "../funjit.h"

int main() {
    funjit::Float a = 3.0f;
    funjit::Float b = 4.0f;
    funjit::Function<funjit::Float, funjit::Float> sqr = [](funjit::Float x) -> funjit::Float { return x * x; };

    funjit::Float c = sqr(a) + sqr(b);
    std::cout << c.generate() << std::endl; 
    return 0;
}