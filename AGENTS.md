# Developing FunJIT

FunJIT is an experimental C++23 library for JIT-compiled functional programming.

Use English for project documentation, code, comments, test descriptions, diagnostics, commit messages, and development discussions.

## Project references

- Read [DESIGN.md](DESIGN.md) before proposing architectural changes. It records agreed decisions and their rationale. Add new decisions there and revisit earlier ones only when new evidence emerges or the user requests it.
- Keep [TODO.md](TODO.md) limited to open issues. Remove completed items and empty sections. Describe completed work and regression tests in the corresponding Git commit message.
- [funjit.h](funjit.h) brings together the public API. [CMakeLists.txt](CMakeLists.txt) defines the executable targets.
- Put automated, self-checking tests in [test/](test/), practical usage examples in [examples/](examples/), and manual feature or generated-code experiments in [experiments/](experiments/).
- GitHub Actions runs CTest on pushes and pull requests. After configuring with `cmake -S . -B build`, run `cmake --build build --target funjit-tests` and `ctest --test-dir build --output-on-failure` locally. Keep `g++` on PATH for the JIT.

## Design principles

- Preserve the functional purity of programs expressed in FunJIT. Account separately for any side effects of running C++ lambdas while constructing those programs.
- Separate mathematical semantics from execution strategy. A `Float` represents a scalar.
- Treat lists as stored or procedural sequences, finite or infinite. Avoid materializing intermediate lists whenever possible.
- Let the compiler choose between sequential, vectorized, and parallel execution. `map` does not imply parallelism.
- Preserve accumulation order in `foldl`. Reserve regrouping for `reduce` when its algebraic and numerical guarantees allow it.
- Preserve currying, composition, polymorphism, and type classes in the API.
- Make design decisions incrementally with the user. Build on the existing implementation and avoid unnecessary rewrites.

## Test-driven development

Follow these steps for each feature, bug fix, or TODO item the user agrees to implement.

1. Before changing the implementation, create a new `test/<name>.cc` file. Start the file with a comment explaining what the test covers, why it matters, and what behavior to expect.
2. CMake automatically registers each `test/*.cc` file as an executable and a CTest test. Use a unique executable name, check the result and exit with a nonzero status on failure.
3. For a bug fix, build and run the test against the original implementation. Confirm that it fails for the expected reason. If it does not reproduce the bug, investigate before changing the implementation.
4. Implement the agreed feature or fix.
5. Rebuild and rerun the same test. Confirm that it passes and run any other affected tests.
6. Keep the test source and its CMake target for regression testing. Tell the user what you tested, what happened, and any limits on verification.
