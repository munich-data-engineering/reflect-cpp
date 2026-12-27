#ifndef RFL_YAML_PARSER_HPP_
#define RFL_YAML_PARSER_HPP_

#include <exception>
#include <utility>

#include "../Generic.hpp"
#include "../parsing/Parser.hpp"
#include "Reader.hpp"
#include "Writer.hpp"

namespace rfl::parsing {

template <class ProcessorsType>
  requires AreReaderAndWriter<yaml::Reader, yaml::Writer, Generic>
struct Parser<yaml::Reader, yaml::Writer, Generic, ProcessorsType> {
  using ReflectionParser = Parser<yaml::Reader, yaml::Writer,
                                  Generic::ReflectionType, ProcessorsType>;

  static Result<Generic> read(const yaml::Reader& _r,
                              const yaml::Reader::InputVarType& _var) {
    const auto wrap_in_generic = [](auto&& _value) -> Result<Generic> {
      try {
        return Generic(std::forward<decltype(_value)>(_value));
      } catch (std::exception& e) {
        return error(e.what());
      }
    };
    // YAML's non-specific "!" tag is used for quoted and literal strings.
    // Respect string tags for Generic without changing explicitly typed reads.
    const auto& node = _var.node_;
    if (node && node.IsScalar() &&
        (node.Tag() == "!" || node.Tag() == "tag:yaml.org,2002:str")) {
      return _r.template to_basic_type<std::string>(_var).and_then(
          wrap_in_generic);
    }
    return ReflectionParser::read(_r, _var).and_then(wrap_in_generic);
  }

  static void write(const yaml::Writer& _w, const Generic& _generic,
                    const auto& _parent) {
    ReflectionParser::write(_w, _generic.reflection(), _parent);
  }

  static schema::Type to_schema(
      std::map<std::string, schema::Type>* _definitions) {
    return ReflectionParser::to_schema(_definitions);
  }
};

}  // namespace rfl::parsing

namespace rfl {
namespace yaml {

template <class T, class ProcessorsType>
using Parser = parsing::Parser<Reader, Writer, T, ProcessorsType>;

}
}  // namespace rfl

#endif
