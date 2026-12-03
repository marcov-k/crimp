#pragma once

#include <filesystem>

bool DirectoryExists(const std::filesystem::path& path);

void SetGoldenDirectory(std::filesystem::path path);

std::filesystem::path GetGoldenDirectory();