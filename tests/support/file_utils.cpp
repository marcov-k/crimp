#include "file_utils.h"

#include <filesystem>
#include <fstream>
#include <string>

std::string ReadFileString(const std::filesystem::path& path, bool& existed)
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