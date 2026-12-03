#pragma once

#include <cstddef>
#include <filesystem>
#include <string>
#include <vector>

struct GoldenOptions
{
	bool update{ false };
	std::filesystem::path rootPath{};
	std::size_t unchangedFiles{ 0 };
	std::vector<std::string> emptied{};
	std::vector<std::string> created{};
	std::vector<std::string> updated{};
};

int RegisterGoldenTests(GoldenOptions& options);

void PrintGoldenUpdateSummary(GoldenOptions& options);