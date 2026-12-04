#pragma once

#include "file_system/file_system.h"
#include <string>

namespace DWind {
void comLs(const DWind::FileSystem &panel);
bool comCd(DWind::FileSystem &panel, const std::string &arg);
bool comMkdir(DWind::FileSystem &panel, const std::string &arg);
bool comRm(DWind::FileSystem &panel, const std::string &arg);
} // namespace DWind
