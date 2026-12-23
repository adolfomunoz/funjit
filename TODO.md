# FunJIT open issues

These items come from a static review. Address them one at a time following [AGENTS.md](AGENTS.md).

## 10.6 — Purity of C++ lambdas

- [ ] Define and document expectations for side effects and capture lifetimes in [UserFunction](src/function.h).
- [ ] Determine when lambdas run during a call to `gen.code(f)` followed by `jit(gen, f)`. Distinguish those executions from calls to the compiled native function.

## Deferred optimizations

### 10.3 — Scope and dependencies

- [ ] Determine where results can be reused across branches and nested loops, accounting for symbolic arguments and the state of each iteration.
- [ ] Identify loop invariants and determine when their computation can safely be hoisted. Preserve conditional evaluation and behavior when a loop runs zero times.
