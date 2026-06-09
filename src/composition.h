#pragma once

#include "function.h"

namespace funjit {

template<typename P, typename R, typename Q>
requires (ConcreteType<P>)
Function<Q, R> operator*(const Function<P, R>& f, const Function<Q, P>& g) {
    return [f, g](const Q& arg) {
        return f(g(arg));
    };
}

} // namespace funjit