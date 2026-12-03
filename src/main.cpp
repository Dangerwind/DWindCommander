#include "file_system/file_system.h"
#include <filesystem>
#include <iostream>
#include <print>
#include <sstream>
#include <system_error>

inline constexpr std::string_view kReset = "\033[0m";
inline constexpr std::string_view kDir = "\033[1;93m"; // папки
inline constexpr std::string_view kFile = "\033[32m";  // файлы
inline constexpr std::string_view kErr = "\033[31m";   // ошибки

int main() {

  std::error_code ec;
  std::filesystem::path curPath = std::filesystem::current_path(ec);
  if (ec) {
    std::println("Ошибочка, {}", ec.message());
    return 1;
  }

  auto onePanel = DWind::FileSystem::create(curPath);
  if (onePanel == std::nullopt) {
    std::println("Критическая ошбочка");
    return 1;
  }

  std::println("-------------------------------");
  std::string line;
  while (std::getline(std::cin, line)) {

    std::istringstream iss(line);
    std::string cmd, arg;
    iss >> cmd;
    if (!(iss >> arg))
      arg.clear();

    if (cmd == "cd") {

      auto newPath = onePanel->getPath();
      if (arg == "..") {
        newPath = newPath.parent_path();
      } else {
        newPath = newPath / arg;
      }

      if (!(onePanel->setPath(newPath))) {
        std::println("{} Отсутствует {} папка{}", kErr, arg, kReset);
      }
      std::println("> Переход в {}", newPath.string());
    } else {
      if (cmd == "ls") {
        std::println("> путь {}", onePanel->getPath().string());
        for (auto element : onePanel->getData()) {
          std::println("{}{}{}", element.is_directory() ? kDir : kFile,
                       element.path().filename().string(), kReset);
        }
      } else {
        std::println("{} Команда {} неизвестна{}", kErr, cmd, kReset);
      }
    }
  }
}