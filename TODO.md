# FunJIT open issues

These items come from a static review. Address them one at a time following [AGENTS.md](AGENTS.md).

## Deferred optimizations

### 10.3 — Scope and dependencies

- [ ] Determine where results can be reused across branches and nested loops, accounting for symbolic arguments and the state of each iteration.
- [ ] Identify loop invariants and determine when their computation can safely be hoisted. Preserve conditional evaluation and behavior when a loop runs zero times.
