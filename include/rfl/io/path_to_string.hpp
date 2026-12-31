#ifndef RFL_IO_PATH_TO_STRING_HPP_
#define RFL_IO_PATH_TO_STRING_HPP_

#include <filesystem>
#include <string>

namespace rfl::io::internal {

/// Returns UTF-8, because path::string() can throw on Windows.
inline std::string path_to_string(const std::filesystem::path& _path) {
  const auto u8 = _path.u8string();
  return std::string(reinterpret_cast<const char*>(u8.c_str()), u8.size());
}

}  // namespace rfl::io::internal

#endif
