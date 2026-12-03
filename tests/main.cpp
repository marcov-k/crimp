#include "framework/crt_setup.h"
#include "framework/error_codes.h"
#include "framework/runner.h"
#include "support/golden.h"
#include "support/golden_paths.h"

#include <cstdio>
#include <cstring>
#include <filesystem>
#include <format>
#include <string>

namespace
{
	void PrintUsage()
	{
		std::fprintf(stderr, "usage: crimp_tests [--list] [--filter <text>] [--test <name>] [--verbose] [--timeout <seconds>] [--no-timeout] [--golden-dir <path>] [--update-golden]\n");
	}
}

int main(int argc, char** argv)
{
	SetUpCRT();

	RunnerOptions runnerOptions{};
	GoldenOptions goldenOptions{};

	for (int i{ 1 }; i < argc; ++i)
	{
		if (std::strcmp(argv[i], "--list") == 0)
		{
			if (goldenOptions.update)
			{
				std::fprintf(stderr, "--list and --update-golden cannot be used together\n");
				return CRIMP_TEST_USAGE_ERROR;
			}
			runnerOptions.list = true;
		}
		else if (std::strcmp(argv[i], "--filter") == 0)
		{
			if (i + 1 >= argc)
			{
				PrintUsage();
				return CRIMP_TEST_USAGE_ERROR;
			}

			runnerOptions.filter = argv[++i];
		}
		else if (std::strcmp(argv[i], "--test") == 0)
		{
			if (i + 1 >= argc)
			{
				PrintUsage();
				return CRIMP_TEST_USAGE_ERROR;
			}

			runnerOptions.test = argv[++i];
		}
		else if (std::strcmp(argv[i], "--verbose") == 0) runnerOptions.verbose = true;
		else if (std::strcmp(argv[i], "--timeout") == 0)
		{
			if (i + 1 >= argc)
			{
				PrintUsage();
				return CRIMP_TEST_USAGE_ERROR;
			}

			++i;
			if (runnerOptions.noTimeout) continue;

			try
			{
				double timeout{ std::stod(argv[i]) };
				if (timeout < 0.0)
				{
					std::fprintf(stderr, "--timeout argument must be positive\n");
					return CRIMP_TEST_USAGE_ERROR;
				}
				runnerOptions.timeout = timeout;
			}
			catch (const std::exception&)
			{
				std::fprintf(stderr, "--timeout argument must be a number\n");
				return CRIMP_TEST_USAGE_ERROR;
			}
		}
		else if (std::strcmp(argv[i], "--no-timeout") == 0)
		{
			runnerOptions.timeout = 0.0;
			runnerOptions.noTimeout = true;
		}
		else if (std::strcmp(argv[i], "--golden-dir") == 0)
		{
			if (i + 1 >= argc)
			{
				PrintUsage();
				return CRIMP_TEST_USAGE_ERROR;
			}

			std::filesystem::path path{ argv[++i] };

			if (!DirectoryExists(path))
			{
				std::fprintf(stderr, "%s\n", std::format("--golden-dir: directory with specified path does not exist: {}", path.string()).c_str());
				return CRIMP_TEST_USAGE_ERROR;
			}

			SetGoldenDirectory(path);
		}
		else if (std::strcmp(argv[i], "--update-golden") == 0)
		{
			if (runnerOptions.list)
			{
				std::fprintf(stderr, "--list and --update-golden cannot be used together\n");
				return CRIMP_TEST_USAGE_ERROR;
			}
			goldenOptions.update = true;
		}
		else { PrintUsage(); return CRIMP_TEST_USAGE_ERROR; }
	}

	int result{};
	if (DirectoryExists(GetGoldenDirectory()))
	{
		result = RegisterGoldenTests(goldenOptions);
		if (result != CRIMP_TEST_SUCCESS) return result;
	}
	else
	{
		std::fprintf(stderr, "warning: could not find golden file directory, skipping golden test registration\n");
	}

	result = RunTests(runnerOptions);
	if (goldenOptions.update) PrintGoldenUpdateSummary(goldenOptions);

	return result;
}