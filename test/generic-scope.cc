// The outer function binds a to Bool and b to Float. Inside abs, a means
// Float. Its argument still belongs to the outer scope, so a cached numeric
// expression must retain its magnitude when the inner function evaluates it.
#include <iostream>
#include "../funjit.h"

using namespace funjit;

int main() {
    using Number = Real<generic::b>;
    Function<generic::a, Number, Number> magnitude =
        [](const auto&, const auto& x) {
            auto doubled = x + x;
            return funjit::abs(ifthenelse(x < -x, doubled, -doubled));
        };
    GeneratorCpp gen;
    try {
        const float actual = jit(gen, magnitude(Bool(true), Float(3.0f)));
        if (actual == 6.0f) return 0;
        std::cerr << "Expected 6, got " << actual << '\n';
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
    }
    return 1;
}
