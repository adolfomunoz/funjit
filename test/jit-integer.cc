// Integer parameters, conditional temporaries and results must all use int.
// Check signed arithmetic and a value beyond exact single-precision range.
#include <iostream>
#include "../funjit.h"

using namespace funjit;

template<class T>
int check() {
    if constexpr (!std::same_as<typename native<T>::type, int>) {
        std::cerr << "Integer must map to native int\n";
        return 1;
    } else {
        Function<T, T, T> distance = [](T x, T y) {
            return ifthenelse(x < y, y - x, x - y);
        };
        GeneratorCpp gen;
        auto f = jit(gen, distance);
        static_assert(std::same_as<decltype(f), int(*)(int, int)>);
        if (T(0).type() == "Integer" && f(-5, 2) == 7 &&
            f(16777217, 0) == 16777217 && f(3, 3) == 0) return 0;
        std::cerr << "Incorrect integer type or distance\n";
        return 1;
    }
}

int main() {
    return check<Integer>();
}
