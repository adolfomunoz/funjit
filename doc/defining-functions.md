# Defining functions with C++ lambdas

A FunJIT lambda builds an expression from symbolic arguments. For example,
when you write `x * x`, the lambda describes a multiplication. The compiled
function performs that multiplication later, when you supply a number.

## Define, inspect and compile a function

In `Function<Float, Float>`, the last type is the result type. All preceding
types are parameters. Use FunJIT types such as `Float` inside the lambda and
native C++ types such as `float` when calling the compiled function.

```cpp
#include "funjit.h"
#include <iostream>

using namespace funjit;

int main() {
    Function<Float, Float> square = [](Float x) {
        std::clog << "Building square\n";
        return x * x;
    };

    GeneratorCpp gen;
    std::cout << gen.code(square);
    auto evaluate = jit(gen, square);
    std::cout << evaluate(3.0f) << '\n';  // 9
    std::cout << evaluate(4.0f) << '\n';  // 16
}
```

With the project root on your include path, compile this example as C++23.
Keep `g++` on your `PATH` for the JIT and keep `gen` alive while you use
`evaluate`. The generator owns the loaded code.

**Why does “Building square” appear twice?**

| Step | What happens in this example |
| --- | --- |
| Define `square` | FunJIT stores the lambda without running its body. |
| Call `gen.code(square)` | FunJIT runs the lambda once with a symbolic argument to produce C++ source. |
| Call `jit(gen, square)` | The JIT calls `gen.code(square)` again and compiles the new source. |
| Call `evaluate` twice | The native function runs twice. Neither call runs the lambda. |

You can skip `gen.code` if you don't need to inspect the source.

## Choose when to supply a value

Capture a fixed setting by value. For example, this factory takes a snapshot
of the scale factor so the returned function can safely outlive the factory.

```cpp
Function<Float, Float> make_scale(float factor) {
    return [factor](Float x) { return x * factor; };
}
```

Capturing `[&factor]` here would leave a dangling reference as soon as
`make_scale` returns. Any object accessed through a reference or pointer must
remain alive through every generation that uses it. Copying a pointer or
capturing `this` does not extend the lifetime of the object it points to.

If the factor should vary between native calls, make it a parameter. You
can also fix the first argument by partial application and build another
function from the result.

```cpp
Function<Float, Float, Float> scale = [](Float factor, Float x) {
    return factor * x;
};
auto twice = scale(Float(2.0f));
Function<Float, Float> twice_plus_one = [twice](Float x) {
    return twice(x) + 1.0f;
};

GeneratorCpp gen;
auto multiply = jit(gen, scale);
auto transform = jit(gen, twice_plus_one);
// multiply(3.0f, 4.0f) returns 12. transform(4.0f) returns 9.
```

Both `scale(Float(2.0f))` and `twice(x)` build symbolic applications.
Supplying the last argument still leaves evaluation deferred.

## Keep repeated expansions consistent

**For the same symbolic inputs and fixed configuration, build mathematically
equivalent expressions every time.** Logging can help diagnose generation,
but the program's result must be independent of how often the generator
expands a lambda and in what order.

For example, avoid using a counter to choose a constant.

```cpp
int count = 0;
Function<Float, Float> shift = [&count](Float x) {
    return x + static_cast<float>(++count);  // Changes on each expansion.
};
```

Here `gen.code(shift)` would show an addition of 1, while a subsequent
`jit(gen, shift)` would compile an addition of 2. Reading a clock, a random
number generator or changing global state can cause the same problem.
Capture a fixed offset by value or pass the offset as a parameter.

Even a single generation can expose these mistakes.

- **Shared expressions.** The generator can reuse `auto y = f(x);` in
  `y + y`. Writing `f(x) + f(x)` creates two applications. Both forms
  should give the same result.
- **Conditions.** Use `ifthenelse` for a symbolic condition. The generator
  can expand both branches even when a native call takes only one. A log
  message in a branch builder cannot tell you which branch ran.
- **Loops.** The C++ generator expands the predicate of `until` before the
  loop and again inside it. A changing threshold could make those two
  checks disagree. The number of expansions tells you nothing about the
  number of native iterations.

FunJIT values and functions can be copied but cannot be reassigned. Give
each intermediate expression a fresh local name. Keep symbolic arguments
within the expression you return. Saving one in an external container for
a later generation can leave it referring to a parameter outside its scope.
Ordinary C++ objects remain mutable, so these precautions also apply to
state accessed through captures, globals and helper functions.
