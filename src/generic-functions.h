#pragma once
#include "generic.h"
#include "function.h"

namespace funjit {

Function<generic::a, generic::a> id = [](const auto& x) { return x; };
Function<generic::a, generic::b, generic::a> constant = [](const auto& x, const auto& y) { return x; };


Function<Function<generic::a, generic::b, generic::c>, generic::b, generic::a, generic::c>
    flip = [](const auto& f, const auto& x, const auto& y) { return f(y, x); };

// Argument Duplicator: Takes a binary function and an argument, and applies the argument to both slots.
// Signature: ((a -> a -> b) -> a -> b)
Function<Function<generic::a, generic::a, generic::b>, generic::a, generic::b> 
    dup = [](const auto& f, const auto& x) { return f(x, x); };

// The Thrush / Apply Combinator: Takes a value and a function, and applies the function to the value.
// Signature: (a -> (a -> b) -> b)
Function<generic::a, Function<generic::a, generic::b>, generic::b> 
    apply = [](const auto& x, const auto& f) { return f(x); };

}   // namespace funjit