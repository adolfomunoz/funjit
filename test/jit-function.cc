// Compile a Fahrenheit-to-Celsius converter once and reuse the JIT function.
// Subtracting 32 before scaling tests section composition order. The chosen
// inputs give exact results, including freezing, boiling and a fractional value.
#include <iostream>
#include "../funjit.h"

using namespace funjit;

int main() {
    Function<Float, Float> convert = (_ / 9.0f) * (5.0f * _) * (_ - 32.0f);

    GeneratorCpp gen;
    auto to_celsius = jit(gen, convert);
    const struct { float fahrenheit, celsius; } cases[] = {
        {-40, -40}, {14, -10}, {32, 0}, {36.5f, 2.5f}, {77, 25}, {212, 100}
    };
    for (auto [fahrenheit, expected] : cases) {
        const float actual = to_celsius(fahrenheit);
        if (actual != expected) {
            std::cerr << fahrenheit << " F expected " << expected << " C"
                      << ", got " << actual << '\n';
            return 1;
        }
    }
    return 0;
}
