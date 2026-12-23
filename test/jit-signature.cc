// A binary callback is one parameter, even though its signature contains
// two arrows. Invoke it with distinct arguments to verify native ordering.
#include <iostream>
#include "../funjit.h"

using namespace funjit;

int main() {
    using Predicate = Function<Float, Float, Bool>;
    Function<Predicate, Float, Bool> compare = [](Predicate pred, Float x) {
        return pred(x, Float(2.0f));
    };
    GeneratorCpp gen;
    try {
        auto f = jit(gen, compare);
        auto less = [](float x, float y) { return x < y; };
        if (f(less, 1.0f) && !f(less, 3.0f)) return 0;
        std::cerr << "Incorrect callback result\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
    }
    return 1;
}
