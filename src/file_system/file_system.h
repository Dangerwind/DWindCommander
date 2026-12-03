#pragma once

#include <filesystem>
#include <optional>
#include <vector>

namespace DWind {

class FileSystem {
private:
  std::filesystem::path path_;
  std::vector<std::filesystem::directory_entry> data_;
  explicit FileSystem(std::filesystem::path path) : path_{std::move(path)} {}

public:
  static std::optional<FileSystem> create(std::filesystem::path new_path);

  bool scan();

  const std::vector<std::filesystem::directory_entry> &getData() const;

  bool setPath(std::filesystem::path new_path);

  std::filesystem::path getPath() const;
};

} // namespace DWind