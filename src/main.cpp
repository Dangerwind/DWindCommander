#include "commands/commands.h"
#include "file_system/file_system.h"
#include <filesystem>
#include <iostream>
#include <print>
#include <sstream>
#include <string>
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
    iss >> std::ws;
    std::getline(iss, arg);
    if ((arg.size() >= 2) && (arg.front() == '"') && (arg.back() == '"')) {
      arg = arg.substr(1, arg.size() - 2);
    }

    if (cmd == "cd")
      DWind::comCd(*onePanel, arg);
    else if (cmd == "ls")
      DWind::comLs(*onePanel);
    else if (cmd == "mkdir")
      DWind::comMkdir(*onePanel, arg);
    else if (cmd == "rm")
      DWind::comRm(*onePanel, arg);
    else if (cmd == "exit")
      break;
    else if (!cmd.empty())
      std::println("{}неизвестная команда '{}'{}", kErr, cmd, kReset);
  }
}