#include "golden.h"

#include "golden_paths.h"
#include "pipeline.h"
#include "../framework/context.h"
#include "../framework/error_codes.h"
#include "../framework/registry.h"
#include "../framework/test.h"

#include <algorithm>
#include <cstddef>
#include <filesystem>
#include <format>
#include <fstream>
#include <functional>
#include <set>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace
{
	struct PhaseData
	{
		std::string extension{};
		std::function<ActualResult(Pipeline&)> func{};
	};

	ActualResult DiagnosticsResult(Pipeline& p)
	{
		return { p.GetRenderedDiagnostics(), true };
	}

	const std::unordered_map<std::string, std::vector<PhaseData>> PHASES
	{
		{
			"lexer", 
			{
				{ ".tokens", [](Pipeline& p) { return p.GetTokenDump(); } },
				{ ".diag", DiagnosticsResult }
			}
		},
		{
			"parser",
			{
				{ ".ast", [](Pipeline& p) { return p.GetAstDump(false); } },
				{ ".diag", DiagnosticsResult }
			}
		},
		{
			"checker",
			{
				{ ".symbols", [](Pipeline& p) { return p.GetSymbolDump(); } },
				{ ".types", [](Pipeline& p) { return p.GetAstDump(true); } },
				{ ".diag", DiagnosticsResult }
			}
		},
		{
			"emitter",
			{
				{ ".ssa", [](Pipeline& p) { return p.GetIL(); } }
			}
		}
	};

	std::string NormalizeText(std::string t)
	{
		std::erase(t, '\r');
		if (!t.empty() && t.back() != '\n')
		{
			t.push_back('\n');
		}
		return std::move(t);
	}

	std::string ReadStringBytes(const std::filesystem::path& path, bool& existed)
	{
		if (!std::filesystem::exists(path))
		{
			existed = false;
			return {};
		}
		existed = true;

		std::ifstream file{ path, std::ios::binary | std::ios::ate };
		if (!file.is_open()) return {};

		std::streamsize size{ file.tellg() };
		file.seekg(0, std::ios::beg);

		std::vector<char> buffer(size);
		if (size > 0)
		{
			file.read(buffer.data(), size);
		}

		return { buffer.begin(), buffer.end() };
	}

	void Update(GoldenOptions& options, const std::filesystem::path& path, std::string_view expected, std::string_view actual)
	{
		if (!GetCurrentTest()->failures.empty()) return;

		if (expected == actual)
		{
			++options.unchangedFiles;
			return;
		}

		bool created{ !std::filesystem::exists(path) };

		std::filesystem::path tempPath{ path };
		tempPath.replace_extension(".crimp_temp");

		std::ofstream file{ tempPath, std::ios::out | std::ios::binary };
		if (!file.is_open())
		{
			std::fprintf(stderr, "%s\n", std::format("could not open expected file to update: {}", path.string()).c_str());
			return;
		}

		file.write(actual.data(), actual.size());
		file.close();
		if (!file)
		{
			std::fprintf(stderr, "%s\n", std::format("failed to write to expected file: {}", path.string()).c_str());
			return;
		}

		std::filesystem::rename(tempPath, path);

		if (actual.empty()) options.emptied.push_back(path.string());
		else if (created) options.created.push_back(path.string());
		else options.updated.push_back(path.string());
	}

	void Compare(GoldenOptions& options, const std::filesystem::path& expectedPath, const ActualResult& actual)
	{
		if (!actual.ran)
		{
			ReportFailure(__FILE__, __LINE__, std::format("{}: stage did not run", expectedPath.filename().string()));
			return;
		}

		std::string actualText{ NormalizeText(actual.text) };
		bool existed{};
		std::string expected{ NormalizeText(ReadStringBytes(expectedPath, existed)) };
		if (options.update)
		{
			Update(options, expectedPath, expected, actualText);
		}
		else if (!existed && expectedPath.extension() != ".diag")
		{
			ReportFailure(__FILE__, __LINE__, std::format("missing expected file: {}", expectedPath.string()));
			return;
		}
		else
		{
			CHECK_TEXT_EQ(expected, actualText);
		}
	}

	void RunGolden(GoldenOptions& options, std::string phase, std::string stem)
	{
		std::filesystem::path pathPhase{ phase };
		std::filesystem::path pathStem{ stem + ".crimp" };
		std::filesystem::path primaryPath{ options.rootPath / pathPhase / pathStem };
		std::filesystem::path fallbackPath{ options.rootPath / "programs" / pathStem };
		std::filesystem::path testPath{};

		if (std::filesystem::exists(primaryPath))
		{
			testPath = primaryPath;
		}
		else if (std::filesystem::exists(fallbackPath))
		{
			testPath = fallbackPath;
		}
		else
		{
			ReportFailure(__FILE__, __LINE__, std::format("could not find golden file - tried paths:\n\t{}\n\t{}", primaryPath.string(), fallbackPath.string()));
			return;
		}

		bool ignore{};
		std::string source{ ReadStringBytes(testPath, ignore) };
		Pipeline pipeline{ source, stem + ".crimp" };

		for (const PhaseData& phaseData : PHASES.at(phase))
		{
			ActualResult result{ phaseData.func(pipeline) };
			std::filesystem::path expectedPath{ options.rootPath / pathPhase / (stem + phaseData.extension) };
			Compare(options, expectedPath, result);
		}
	}
}

int RegisterGoldenTests(GoldenOptions& options)
{
	options.rootPath = GetGoldenDirectory();
	for (const auto& phase : PHASES)
	{
		auto phaseDir{ options.rootPath / phase.first };
		std::set<std::string> stems{};
		for (const auto& file : std::filesystem::directory_iterator(phaseDir))
		{
			const std::filesystem::path& filePath{ file.path() };
			if (std::find_if(phase.second.begin(), phase.second.end(), [&filePath](const PhaseData& d) { return d.extension == filePath.extension().string(); }) != phase.second.end()
				|| filePath.extension() == ".crimp")
			{
				stems.insert(filePath.stem().string());
			}
		}

		for (const std::string& stem : stems)
		{
			std::string name{ std::format("{}/{}", phase.first, stem) };
			if (std::find_if(Registry().begin(), Registry().end(), [&name](const TestEntry& t) { return t.name == name; }) != Registry().end())
			{
				std::fprintf(stderr, "%s\n", std::format("test with name '{}' already registered", name).c_str());
				return CRIMP_TEST_USAGE_ERROR;
			}
			RegisterTest(std::format("{}/{}", phase.first, stem), [&options, phase = phase.first, stem]() { RunGolden(options, phase, stem); });
		}
	}

	return CRIMP_TEST_SUCCESS;
}

void PrintGoldenUpdateSummary(GoldenOptions& options)
{
	std::printf("%s\n", std::format("\nGolden Update:\n{} created, {} updated, {} emptied, {} unchanged",
		options.created.size(), options.updated.size(), options.emptied.size(), options.unchangedFiles).c_str());

	if (options.emptied.size() > 0)
	{
		std::sort(options.emptied.begin(), options.emptied.end());
		std::printf("  emptied:\n");
		for (const std::string& empty : options.emptied)
		{
			std::printf("    %s\n", empty.c_str());
		}
	}

	if (options.created.size() > 0)
	{
		std::sort(options.created.begin(), options.created.end());
		std::printf("  created:\n");
		for (const std::string& create : options.created)
		{
			std::printf("    %s\n", create.c_str());
		}
	}

	if (options.updated.size() > 0)
	{
		std::sort(options.updated.begin(), options.updated.end());
		std::printf("  updated:\n");
		for (const std::string& update : options.updated)
		{
			std::printf("    %s\n", update.c_str());
		}
	}

	std::printf("\nreview the changes with git diff before committing\n");
}