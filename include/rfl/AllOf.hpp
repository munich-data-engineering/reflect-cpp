#ifndef RFL_ALLOF_HPP_
#define RFL_ALLOF_HPP_

#include <memory>
#include <optional>
#include <type_traits>
#include <utility>
#include <vector>

#include "Result.hpp"
#include "parsing/schema/ValidationType.hpp"

namespace rfl {

namespace internal {

// Unmanaged Error slot: avoids a destructor on the happy path so compilers
// inline multi-constraint AllOf chains cleanly.
union AllOfErrorBox {
  char empty_;
  Error err_;
  AllOfErrorBox() noexcept : empty_{} {}
  ~AllOfErrorBox() noexcept {}
  AllOfErrorBox(const AllOfErrorBox&) = delete;
  AllOfErrorBox& operator=(const AllOfErrorBox&) = delete;
};

template <class Constraint, class T>
inline bool all_of_step(T& _value, AllOfErrorBox& _err_box) {
  auto res = Constraint::validate(std::move(_value));
  if (res) {
    _value = std::move(*res);
    return true;
  }
  std::construct_at(&_err_box.err_, std::move(res).error());
  return false;
}

}  // namespace internal

/// Requires that all of the constraints C and Cs be true.
template <class C, class... Cs>
struct AllOf {
  /// Validates that all constraints are satisfied.
  /// @param _value The value to validate
  /// @return The value if all constraints pass, otherwise an error
  template <class T>
  static rfl::Result<T> validate(T _value) noexcept {
    if constexpr (sizeof...(Cs) == 0) {
      return C::validate(std::move(_value));
    } else if constexpr (std::is_move_assignable_v<T>) {
      internal::AllOfErrorBox err_box;
      if (internal::all_of_step<C>(_value, err_box) &&
          (internal::all_of_step<Cs>(_value, err_box) && ...)) {
        return std::move(_value);
      }
      rfl::Result<T> out = error(std::move(err_box.err_));
      std::destroy_at(&err_box.err_);
      return out;
    } else {
      std::optional<rfl::Result<T>> cur(C::validate(std::move(_value)));
      if (*cur) {
        (void)(static_cast<bool>(cur.emplace(Cs::validate(std::move(**cur)))) &&
               ...);
      }
      return std::move(*cur);
    }
  }

  /// Converts the validator to a JSON schema type.
  /// @return A ValidationType representing all-of schema
  template <class T>
  static parsing::schema::ValidationType to_schema() {
    using ValidationType = parsing::schema::ValidationType;
    const auto types = std::vector<ValidationType>(
        {C::template to_schema<T>(), Cs::template to_schema<T>()...});
    return ValidationType{ValidationType::AllOf{.types_ = types}};
  }
};

}  // namespace rfl

#endif
