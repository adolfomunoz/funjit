#pragma once
#include "generic.h"
#include "function.h"

namespace funjit {

Function<generic::a, generic::a> id = [](const auto& x) { return x; };
Function<generic::a, generic::b, generic::a> constant = [](const auto& x, const auto& y) { return x; };


Function<Function<generic::a, generic::b, generic::c>, generic::b, generic::a, generic::c>
    flip = [](const auto& f, const auto& x, const auto& y) { return f(y, x); };


}   // namespace funjit