#ifndef RFL_TOML_PARSER_HPP_
#define RFL_TOML_PARSER_HPP_

#include <map>
#include <string>
#include <toml++/toml.hpp>

#include "../Result.hpp"
#include "../always_false.hpp"
#include "../parsing/Parent.hpp"
#include "../parsing/Parser.hpp"
#include "../parsing/schema/Type.hpp"
#include "Reader.hpp"
#include "Writer.hpp"

namespace rfl::parsing {

/// TOML has native date and time types (local date, local time, local and
/// offset date-time). toml::date, toml::time and toml::date_time map to them
/// directly instead of being read and written as structs.
template <class T, class ProcessorsType>
struct ParserTOMLDateTime {
  using R = toml::Reader;
  using W = toml::Writer;

  using InputVarType = typename R::InputVarType;

  using ParentType = Parent<W>;

  static Result<T> read(const R& _r, const InputVarType& _var) noexcept {
    return _r.template to_basic_type<T>(_var);
  }

  template <class P>
  static void write(const W& _w, const T& _value, const P& _parent) {
    ParentType::add_value(_w, _value, _parent);
  }

  static schema::Type to_schema(
      std::map<std::string, schema::Type>* /*_definitions*/) {
    static_assert(rfl::always_false_v<ProcessorsType>,
                  "toml::date / toml::time / toml::date_time cannot be "
                  "expressed in a schema.");
    return schema::Type{};
  }
};

template <class ProcessorsType>
struct Parser<toml::Reader, toml::Writer, ::toml::date, ProcessorsType>
    : ParserTOMLDateTime<::toml::date, ProcessorsType> {};

template <class ProcessorsType>
struct Parser<toml::Reader, toml::Writer, ::toml::time, ProcessorsType>
    : ParserTOMLDateTime<::toml::time, ProcessorsType> {};

template <class ProcessorsType>
struct Parser<toml::Reader, toml::Writer, ::toml::date_time, ProcessorsType>
    : ParserTOMLDateTime<::toml::date_time, ProcessorsType> {};

}  // namespace rfl::parsing

namespace rfl::toml {

template <class T, class ProcessorsType>
using Parser = parsing::Parser<Reader, Writer, T, ProcessorsType>;

}  // namespace rfl::toml

#endif
