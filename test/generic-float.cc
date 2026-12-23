// Generic abs and max applied to Floats must generate compilable C++.
// An unresolved temporary type prevents JIT compilation. Check that abs
// returns the magnitude and max preserves positive values and clamps negatives.
#include <exception>
#include <iostream>
#include "../funjit.h"

using namespace funjit;

bool check_abs() {
    Float a = -3.0f;
    Float magnitude = funjit::abs(a);
    GeneratorCpp gen;
    try {
        const float actual = jit(gen, magnitude);
        if (actual == 3.0f) return true;
        std::cerr << "abs(-3) expected 3, got " << actual << '\n';
    } catch (const std::exception& error) {
        std::cerr << "abs(a) failed: " << error.what() << '\n';
    }
    return false;
}

bool check_max() {
    Function<Float, Float> curve = (_ + 1.0f) * (3.0f - _);
    Function<Float, Float> clamped = [curve](Float x) {
        return funjit::max(Float(0.0f), curve(x));
    };
    GeneratorCpp gen;
    try {
        auto evaluate = jit(gen, clamped);
        const struct { float x, expected; } cases[] = {{1, 3}, {5, 0}};
        for (auto [x, expected] : cases) {
            const float actual = evaluate(x);
            if (actual != expected) {
                std::cerr << "clamped(" << x << ") expected " << expected
                          << ", got " << actual << '\n';
                return false;
            }
        }
        return true;
    } catch (const std::exception& error) {
        std::cerr << "max(0, curve(x)) failed: " << error.what() << '\n';
        return false;
    }
}

int main() {
    const bool magnitude = check_abs();
    const bool clamped = check_max();
    return magnitude && clamped ? 0 : 1;
}
