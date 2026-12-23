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

## 003 — Scope generic type bindings to each lambda application

During generation, `UserFunction` builds a local `GeneticTypeMapping` from its declared generic parameters and the types of its actual arguments in the caller's scope. A deferred argument expression keeps the caller's bindings. This lets two nested lambdas use the same variable name for different types.

The generator uses these bindings when declaring intermediate results. A comparison can return `Bool` while its operands require `Float` temporaries, so the final result type alone cannot determine their types. Compile-time substitution still determines the public application signature.

## 004 — Preserve parameter structure for native declarations

Build the generator's signature from `arguments_tuple` and `return_type`. Each function parameter has its own nested signature, so a callback occupies one argument slot regardless of its arity. The C++ generator uses that structure for both the function pointer declaration and the callable symbol. This keeps the generated parameter list consistent with `native<Function<...>>` even when the display string contains nested arrows.

## 005 ? JIT function pointers borrow their generator's modules

A function pointer returned by `jit` with `GeneratorCpp` remains callable across resets and later compilations until the generator is destroyed. Keep the generator alive for every call through the pointer. Scalar results are ordinary values and can outlive the generator.

Each compilation reserves a unique directory under the working directory. The generator retains successful modules until destruction, including those used to evaluate scalars. A failed compilation, load or symbol lookup releases only its own resources. Cleanup unloads each library before attempting to remove its directory.

See [jit-modules.cc](test/jit-modules.cc) for the lifetime and cleanup tests.

## 006 — Keep symbolic bindings immutable

Concrete values, generic values and functions retain their expression node for their lifetime. Copy construction shares the node. We explicitly delete assignment to express the API contract and store a `const std::shared_ptr<Op>` to enforce it internally. The pointer is fixed while the operation's interface stays unchanged.

This prevents a lambda from rebinding a captured FunJIT object between expansions. It also rules out reassigning a local symbolic accumulator in a C++ loop. Native C++ state can still change, so expression builders must remain consistent across expansions.

See [immutable-bindings.cc](test/immutable-bindings.cc) for copy and assignment checks.
