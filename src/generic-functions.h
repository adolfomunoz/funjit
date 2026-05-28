#pragma once
#include "generic.h"
#include "function.h"

namespace funjit {

Function<generic::a, generic::a> id = [](const auto& x) { return x; };
Function<generic::a, generic::b, generic::a> constant = [](const auto& x, const auto& y) { return x; };


}   // namespace funjit