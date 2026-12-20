#pragma once

#include <filesystem>
#include <string>

std::string ReadFileString(const std::filesystem::path& path, bool& existed);