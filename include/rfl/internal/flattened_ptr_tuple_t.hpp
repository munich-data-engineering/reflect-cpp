#ifndef RFL_INTERNAL_FLATTENED_PTR_TUPLE_T_HPP_
#define RFL_INTERNAL_FLATTENED_PTR_TUPLE_T_HPP_

#include <type_traits>
#include <utility>

#include "to_flattened_ptr_tuple.hpp"

namespace rfl {
namespace internal {

template <class T>
using flattened_ptr_tuple_t =
    decltype(to_flattened_ptr_tuple<T>(std::declval<T>()));

}  // namespace internal
}  // namespace rfl

#endif
