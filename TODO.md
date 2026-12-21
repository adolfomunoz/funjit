# FunJIT open issues

These items come from a static review. Address them one at a time following [AGENTS.md](AGENTS.md).

## 10.2 — Subexpression reuse

- [ ] Review the use of `shared_ptr::use_count()` in [GeneratorCpp::generate](src/generator-cpp.h). Distinguish C++ ownership counts from uses in the program.
- [ ] Check whether a result is available before traversing the expression again with `accept()`. Verify that reusing the same `until` result in `a + a` generates a single loop.

## 10.3 — Scope and dependencies

- [ ] Determine where results can be reused across branches and nested loops, accounting for symbolic arguments and the state of each iteration.
- [ ] Identify loop invariants and determine when their computation can safely be hoisted. Preserve conditional evaluation and behavior when a loop runs zero times.

## 10.4 — Types and signatures

- [ ] Investigate why [typeclasses.cc](experiments/typeclasses.cc) emits `generic tmp_0;` for `abs(a)`. The experiment prints the generated source without compiling it.
  The same invalid declaration prevents JIT compilation of a `Float -> Float` lambda returning `funjit::max(Float(0.0f), curve(x))` with `curve = (_ + 1.0f) * (3.0f - _)`.
- [ ] Review how [GeneratorCpp](src/generator-cpp.h) parses signature strings, especially arrows inside parentheses. Evaluate using `arguments_tuple` and `return_type` to preserve type structure.
- [ ] Complete [Integer](src/integer.h) support in [native](src/native.h), [TypeInfo](src/typeinfo.h), and the C++ generator. Test both parameters and return values.

## 10.5 — Temporary files and JIT module lifetimes

- [ ] Reproduce issues caused by fixed filenames and the single module that [GeneratorCpp](src/generator-cpp.h) keeps loaded. Test two functions compiled in succession and two generators in use at the same time.
- [ ] Define how long pointers returned by [jit](src/jit.h) remain valid when the generator recompiles code or is destroyed. Review module unloading and file cleanup, including error paths.

## 10.6 — Purity of C++ lambdas

- [ ] Define and document expectations for side effects and capture lifetimes in [UserFunction](src/function.h).
- [ ] Determine when lambdas run during a call to `gen.code(f)` followed by `jit(gen, f)`. Distinguish those executions from calls to the compiled native function.
