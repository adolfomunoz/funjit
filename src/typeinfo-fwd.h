#pragma once
#include <string>

namespace funjit {

/**
 * @brief Forward declaration of TypeInfo. The full specializations are in typeinfo.h.
 * Include this header from files that cannot include typeinfo.h due to circular
 * dependencies (e.g. type.h, function.h). TypeInfo<T>::name() may only be called
 * at a point where typeinfo.h has already been included (e.g. from funjit.h).
 */
template<typename T>
struct TypeInfo;

} // namespace funjit
