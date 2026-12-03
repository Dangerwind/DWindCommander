#include "file_system.h"
#include <filesystem>
// #include <optional>
// #include <print>
#include <system_error>

namespace DWind {

std::optional<FileSystem> FileSystem::create(std::filesystem::path path) {
  FileSystem fs(std::move(path));
  if (!fs.scan())
    return std::nullopt;
  return fs;
}

bool FileSystem::scan() {

  std::error_code ec;
  std::filesystem::directory_iterator it(path_, ec);
  if (ec)
    return false;

  data_.clear();
  for (const auto &entry : it) {
    data_.push_back(entry);
  }
  return true;
}

const std::vector<std::filesystem::directory_entry> &
FileSystem::getData() const {
  return data_;
}

bool FileSystem::setPath(std::filesystem::path new_path) {

  FileSystem temp{std::move(new_path)};
  if (!temp.scan())
    return false;

  path_ = std::move(temp.path_);
  data_ = std::move(temp.data_);

  return true;
}

std::filesystem::path FileSystem::getPath() const { return path_; }

} // namespace DWind