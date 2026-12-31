#ifndef RFL_IO_SAVE_BYTES_HPP_
#define RFL_IO_SAVE_BYTES_HPP_

#include <filesystem>
#include <fstream>

#include "../Result.hpp"
#include "path_to_string.hpp"

namespace rfl {
namespace io {

template <class T, class WriteFunction>
Result<Nothing> save_bytes(const std::filesystem::path& _fname, const T& _obj,
                           const WriteFunction& _write) {
  try {
    std::ofstream output(_fname, std::ios::out | std::ios::binary);
    if (!output.is_open()) {
      return error("Unable to open file '" + internal::path_to_string(_fname) +
                   "' for writing.");
    }
    _write(_obj, output);
    output.close();
    if (!output) {
      return error("Unable to write or close file '" +
                   internal::path_to_string(_fname) + "'.");
    }
  } catch (const std::exception& e) {
    return error(e.what());
  }
  return Nothing{};
}

}  // namespace io
}  // namespace rfl

#endif
