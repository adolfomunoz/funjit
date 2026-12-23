// Copying a symbolic value or function must preserve its expression node.
// Reject assignment so a lambda cannot rebind a captured FunJIT object
// between expansions, including through a temporary or partial application.
#include "../funjit.h"
#include "../src/integer.h"
#include <iostream>
#include <type_traits>

using namespace funjit;

template<class T>
bool immutable(const T& original) {
    const T copy(original);
    if (copy.get_op() != original.get_op() ||
        std::is_copy_assignable_v<T> || std::is_move_assignable_v<T>) {
        std::cerr << original.type() << " must share its node on copy and reject assignment\n";
        return false;
    }
    return true;
}

int main() {
    Function<Float, Float, Float> add = [](Float x, Float y) { return x + y; };
    Float x = 1.0f;
    bool ok = immutable(x);
    ok &= immutable(Integer(1));
    ok &= immutable(Bool(true));
    ok &= immutable(generic::a(x));
    ok &= immutable(add);
    ok &= immutable(add(x));
    ok &= immutable(add(x, x));
    return ok ? 0 : 1;
}
