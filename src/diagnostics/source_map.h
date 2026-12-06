#pragma once

#include "../common/span.h"

#include <cstddef>
#include <cstdint>
#include <deque>
#include <string>
#include <string_view>
#include <vector>

struct LineCol
{
	std::size_t line; // starting at index 1
	std::size_t col; // starting at index 1
};

struct SourceFile
{
	std::string path;
	std::string text;
	std::vector<std::size_t> lineStarts;
};

class SourceMap
{
public:
	FileId Add(std::string path, std::string text);

	const SourceFile& File(FileId id) const;

	LineCol Locate(FileId id, std::size_t offset) const;

	std::string_view LineText(FileId id, std::size_t line) const; // starting at index 1

private:
	std::deque<SourceFile> _files;
};