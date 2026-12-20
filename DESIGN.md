# FunJIT design decisions

This document records agreed architectural decisions. Discuss open proposals separately.

## 001 — Currying also represents function application

**Decision.** Keep the existing representation based on `Function` and `Curried`. The chain of applications already represents both partial and full application.

Given `Function<Float, Float, Float> f` and `Float` arguments, `f(x)` produces a `Function<Float, Float>` and `f(x)(y)` produces a symbolic `Float`. Each step adds a `Curried` node that holds the argument and the preceding operation.

The outermost node identifies the application. Two applications can share the same primitive while having distinct outermost nodes. Reusing the same symbolic value allows expressions to share its node.

A fully applied expression can remain unevaluated. Expanding a C++ lambda body or inspecting the resulting operations is a separate concern. We need no additional representation just to indicate that all arguments have been supplied.

See [src/function.h](src/function.h) and [src/op.h](src/op.h) for the implementation.

## 002 — Separate generated temporaries from expression identity

[GeneratorCpp](src/generator-cpp.h) allocates fresh `tmp_*` names for loop state and complex conditional results. All blocks share one counter per generated function. Using a primitive's ID here would cause independent applications to overwrite each other's state.

Keep `v_*` names tied to the outermost expression node for subexpression reuse. See [application-identity.cc](test/application-identity.cc) for the regression test.
