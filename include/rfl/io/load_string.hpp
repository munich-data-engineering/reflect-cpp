#ifndef RFL_IO_LOAD_STRING_HPP_
#define RFL_IO_LOAD_STRING_HPP_

#include <filesystem>
#include <string>

#include "../Result.hpp"
#include "load_file.hpp"

namespace rfl {
namespace io {

inline Result<std::string> load_string(const std::filesystem::path& _fname) {
  return internal::load_file<std::string>(_fname, std::ios::in);
}

}  // namespace io
}  // namespace rfl

#endif
