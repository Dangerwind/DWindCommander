#include "file_system/file_system.h"
#include <algorithm>
#include <filesystem>
#include <print>
#include <string>
#include <system_error>
#include <utility>

namespace DWind {

inline constexpr std::string_view kReset = "\033[0m";
inline constexpr std::string_view kDir = "\033[1;93m"; // папки
inline constexpr std::string_view kFile = "\033[32m";  // файлы
inline constexpr std::string_view kErr = "\033[31m";   // ошибки

void comLs(const DWind::FileSystem &panel) {
  auto data = panel.getData();

  std::sort(data.begin(), data.end(),
            [](const std::filesystem::directory_entry &a,
               const std::filesystem::directory_entry &b) {
              return std::make_pair(!a.is_directory(), a.path().filename()) <
                     std::make_pair(!b.is_directory(), b.path().filename());
            });

  std::println("> путь {}", panel.getPath().string());
  for (const auto &element : data) {
    std::println("{}{}{}", element.is_directory() ? kDir : kFile,
                 element.path().filename().string(), kReset);
  }
}

bool comCd(DWind::FileSystem &panel, const std::string &arg) {

  auto newPath = panel.getPath();
  if (arg == "..") {
    newPath = newPath.parent_path();
  } else {
    newPath = newPath / arg;
  }

  if (!panel.setPath(newPath)) {
    std::println("{} Отсутствует {} папка{}", kErr, arg, kReset);
    return false;
  }
  std::println("> Переход в {}", newPath.string());
  return true;
}

bool comMkdir(DWind::FileSystem &panel, const std::string &arg) {
  if (arg.empty()) {
    std::println("{}нет аргумента{}", kErr, kReset);
    return false;
  }

  std::error_code ec;
  bool mkdir_flag =
      std::filesystem::create_directory(panel.getPath() / arg, ec);
  if (ec) {
    std::println("{}Ошибка {}{}", kErr, ec.message(), kReset);
    return false;
  }
  if (!mkdir_flag) {
    std::println("{}Папка {} не создана!{}", kErr, arg, kReset);
    return false;
  }

  panel.scan();

  return true;
}

bool comRm(DWind::FileSystem &panel, const std::string &arg) {
  if (arg.empty()) {
    std::println("{}нет аргумента{}", kErr, kReset);
    return false;
  }

  const auto target = panel.getPath() / arg;
  std::error_code ec;

  if (!std::filesystem::exists(target, ec)) {
    std::println("{}Путь {} не найден{}", kErr, arg, kReset);
    return false;
  }

  bool removed_flag = std::filesystem::remove(panel.getPath() / arg, ec);
  if (ec) {
    std::println("{} Ошибка {}{}", kErr, ec.message(), kReset);
    return false;
  }
  if (!removed_flag) {
    std::println("{} Не удалилось {}", kErr, kReset);
    return false;
  }
  panel.scan();
  return true;
}

} // namespace DWind