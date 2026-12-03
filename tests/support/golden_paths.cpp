#include "golden_paths.h"

#include <filesystem>
#include <utility>

namespace
{
	std::filesystem::path goldenDir{};
}

bool DirectoryExists(const std::filesystem::path& path)
{
	std::error_code error;
	return std::filesystem::is_directory(path, error) && !error;
}

void SetGoldenDirectory(std::filesystem::path path)
{
	goldenDir = std::move(path);
}

std::filesystem::path GetGoldenDirectory()
{
	if (!goldenDir.empty()) return goldenDir;

	return std::filesystem::path{ CRIMP_TEST_DATA_DIR };
}