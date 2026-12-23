// C++ owners must not force a temporary for a single use. Conversely, using
// one until result twice must emit one loop and return twice its final value.
#include "../funjit.h"
#include <iostream>

using namespace funjit;

int main() {
    GeneratorCpp gen;
    const Float x = 10.0f;
    const Float sum = x + 1.0f;
    const Float once = sum - x;
    const auto single = gen.code(once);
    bool ok = single.find("v_") == std::string::npos;
    if (!ok) std::cerr << "Unexpected single-use temporary\n" << single << '\n';
    const auto fragment = gen.generate(once, {});
    if (fragment.find('+') == std::string::npos || fragment.find('-') == std::string::npos) {
        std::cerr << "Expected a complete arithmetic fragment\n";
        ok = false;
    }

    Function<Float, Bool> done = [](Float n) { return n < 4.0f; };
    Function<Float, Float> step = [](Float n) { return n - 1.0f; };
    const Float a = until(done, step, x);
    const Float twice = a + a;
    const auto shared = gen.code(twice);
    if (shared.find("while") == std::string::npos ||
        shared.find("while") != shared.rfind("while") || jit(gen, twice) != 6.0f) {
        std::cerr << "Expected one loop and result 6\n" << shared << '\n';
        ok = false;
    }
    return ok ? 0 : 1;
}
