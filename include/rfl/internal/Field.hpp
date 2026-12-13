#ifndef RFL_INTERNAL_FIELD_TUPLE_T_HPP_
#define RFL_INTERNAL_FIELD_TUPLE_T_HPP_

#include <type_traits>
#include <utility>

#include "copy_to_field_tuple.hpp"

namespace rfl {
namespace internal {

template <class T>
using field_tuple_t = decltype(copy_to_field_tuple<T>(std::declval<T>()));

}
}  // namespace rfl

#endif
