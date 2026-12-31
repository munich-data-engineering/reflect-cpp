#ifndef RFL_IO_SAVE_STRING_HPP_
#define RFL_IO_SAVE_STRING_HPP_

#include <filesystem>
#include <fstream>

#include "../Result.hpp"
#include "path_to_string.hpp"

namespace rfl {
namespace io {

template <class T, class WriteFunction>
Result<Nothing> save_string(const std::filesystem::path& _fname, const T& _obj,
                            const WriteFunction& _write) {
  try {
    std::ofstream outfile;
    outfile.open(_fname);
    if (!outfile.is_open()) {
      return error("Unable to open file '" + internal::path_to_string(_fname) +
                   "' for writing.");
    }
    _write(_obj, outfile);
    outfile.close();
    if (!outfile) {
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
