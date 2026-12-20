// Independent applications of the same primitive must keep separate results.
// Sharing temporary names makes two loops or two complex conditionals overwrite
// each other's state. Their differences must be 3 - 7 and 5 - 9 respectively.
#include <iostream>
#include "../funjit.h"

using namespace funjit;

bool check(const char* name, const Float& expression, float expected) {
    GeneratorCpp gen;
    const float actual = jit(gen, expression);
    if (actual == expected) return true;
    std::cerr << name << " expected " << expected << ", got " << actual
              << '\n' << gen.code(expression) << '\n';
    return false;
}

int main() {
    Function<Float, Bool> reached_three = [](Float x) { return x < 4.0f; };
    Function<Float, Bool> reached_seven = [](Float x) { return x < 8.0f; };
    Function<Float, Float> decrement = [](Float x) { return x - 1.0f; };
    const Float x = 10.0f;
    const Float y = 12.0f;

    const bool loops = check("until",
        until(reached_three, decrement, x) - until(reached_seven, decrement, y),
        -4.0f);
    // Let construction temporaries expire before generation so extra owners
    // do not cause the generator to copy each branch result into a cache.
    const Float difference =
        ifthenelse(x < y, x - 5.0f, x + 1.0f) -
        ifthenelse(y < x, y + 1.0f, y - 3.0f);
    const bool branches = check("ifthenelse", difference, -4.0f);
    return loops && branches ? 0 : 1;
}
