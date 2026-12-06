#include "../framework/test.h"

#include "diagnostics/source_map.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>

// Add

TEST(source_map, path_and_text_unchanged)
{
	SourceMap source{};

	std::string text{ "test file" };
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	const SourceFile& file{ source.File(id) };

	CHECK_TEXT_EQ(text, file.text);
	CHECK_TEXT_EQ(path, file.path);
}

TEST(source_map, file_ids_and_data)
{
	SourceMap source{};

	std::string text1{ "test 1" };
	std::string path1{ "test1.crimp" };
	std::string text2{ "test 2" };
	std::string path2{ "test2.crimp" };
	std::string text3{ "test 3" };
	std::string path3{ "test3.crimp" };

	FileId id1{ source.Add(path1, text1) };
	FileId id2{ source.Add(path2, text2) };
	FileId id3{ source.Add(path3, text3) };

	CHECK_EQ(id2, id1 + 1);
	CHECK_EQ(id3, id2 + 1);

	const SourceFile& file1{ source.File(id1) };
	const SourceFile& file2{ source.File(id2) };
	const SourceFile& file3{ source.File(id3) };

	std::uintptr_t file1Ptr{ reinterpret_cast<std::uintptr_t>(file1.text.data()) };
	std::uintptr_t file2Ptr{ reinterpret_cast<std::uintptr_t>(file2.text.data()) };
	std::uintptr_t file3Ptr{ reinterpret_cast<std::uintptr_t>(file3.text.data()) };

	std::size_t diffPtr1Ptr2;
	std::size_t requiredDiffPtr1Ptr2;
	if (file2Ptr > file1Ptr)
	{
		diffPtr1Ptr2 = file2Ptr - file1Ptr;
		requiredDiffPtr1Ptr2 = file1.text.size();
	}
	else
	{
		diffPtr1Ptr2 = file1Ptr - file2Ptr;
		requiredDiffPtr1Ptr2 = file2.text.size();
	}

	std::size_t diffPtr2Ptr3;
	std::size_t requiredDiffPtr2Ptr3;
	if (file3Ptr > file2Ptr)
	{
		diffPtr2Ptr3 = file3Ptr - file2Ptr;
		requiredDiffPtr2Ptr3 = file2.text.size();
	}
	else
	{
		diffPtr2Ptr3 = file2Ptr - file3Ptr;
		requiredDiffPtr2Ptr3 = file3.text.size();
	}

	CHECK(diffPtr1Ptr2 >= requiredDiffPtr1Ptr2);
	CHECK(diffPtr2Ptr3 >= requiredDiffPtr2Ptr3);
}

TEST(source_map, empty_file_preserved)
{
	SourceMap source{};

	std::string text{};
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	const SourceFile& file{ source.File(id) };
	
	CHECK(file.text.empty());
}

TEST(source_map, file_with_non_ascii_preserved)
{
	SourceMap source{};

	std::string text{ "tést file" };
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	const SourceFile& file{ source.File(id) };

	CHECK_TEXT_EQ(text, file.text);
}

TEST(source_map, path_with_non_ascii_preserved)
{
	SourceMap source{};

	std::string text{ "test file" };
	std::string path{ "tést.crimp" };

	FileId id{ source.Add(path, text) };

	const SourceFile& file{ source.File(id) };

	CHECK_TEXT_EQ(path, file.path);
}

TEST(source_map, path_with_separators_preserved)
{
	SourceMap source{};

	std::string text{ "test file" };
	std::string path{ "tests\\test.crimp" };

	FileId id{ source.Add(path, text) };

	const SourceFile& file{ source.File(id) };

	CHECK_TEXT_EQ(path, file.path);
}

// BOM

TEST(source_map, leading_bom_stripped)
{
	SourceMap source{};

	std::string strippedText{ "test file" };
	std::string text{ "\xEF\xBB\xBF" + strippedText };
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	const SourceFile& file{ source.File(id) };

	CHECK_TEXT_EQ(strippedText, file.text);
	
	LineCol lc{ source.Locate(id, 0) };

	CHECK_EQ(lc.line, 1);
	CHECK_EQ(lc.col, 1);
}

TEST(source_map, bom_in_middle)
{
	SourceMap source{};

	std::string text{ "test \xEF\xBB\xBF file" };
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	const SourceFile& file{ source.File(id) };

	CHECK_TEXT_EQ(text, file.text);
}

TEST(source_map, two_boms_at_start)
{
	SourceMap source{};

	std::string strippedText{ "\xEF\xBB\xBFtest file" };
	std::string text{ "\xEF\xBB\xBF" + strippedText };
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	const SourceFile& file{ source.File(id) };

	CHECK_TEXT_EQ(strippedText, file.text);
}

TEST(source_map, only_bom_becomes_empty)
{
	SourceMap source{};

	std::string text{ "\xEF\xBB\xBF" };
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	const SourceFile& file{ source.File(id) };

	CHECK(file.text.empty());
}

TEST(source_map, partial_bom_not_stripped)
{
	SourceMap source{};

	std::string text{ "\xEF\xBBtest file" };
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	const SourceFile& file{ source.File(id) };

	CHECK_TEXT_EQ(text, file.text);
}

// Line table and Locate

TEST(source_map, empty_file_has_one_line)
{
	SourceMap source{};

	std::string text{};
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	const SourceFile& file{ source.File(id) };

	CHECK_EQ(file.lineStarts.size(), 1);

	LineCol lc0{ source.Locate(id, 0) };

	CHECK_EQ(lc0.line, 1);
	CHECK_EQ(lc0.col, 1);
}

TEST(source_map, single_line_with_no_newline)
{
	SourceMap source{};

	std::string text{ "test file" };
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	for (std::size_t offset{ 0 }; offset < text.size(); ++offset)
	{
		LineCol lc{ source.Locate(id, offset) };

		CHECK_EQ(lc.line, 1);
		CHECK_EQ(lc.col, offset + 1);
	}
}

TEST(source_map, locate_at_line_start)
{
	constexpr std::size_t lines{ 5 };

	SourceMap source{};

	std::string line{ "test" };
	std::string text{};
	for (std::size_t i{ 0 }; i < lines; ++i)
	{
		text.append(line);
		text.push_back('\n');
	}
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	const SourceFile& file{ source.File(id) };

	for (std::size_t i{ 0 }; i < lines; ++i)
	{
		LineCol lc{ source.Locate(id, file.lineStarts[i]) };

		CHECK_EQ(lc.line, i + 1);
		CHECK_EQ(lc.col, 1);
	}
	LineCol lc{ source.Locate(id, file.lineStarts.back()) };
	CHECK_EQ(lc.line, lines + 1);
	CHECK_EQ(lc.col, 1);
}

TEST(source_map, locate_one_byte_into_line)
{
	constexpr std::size_t lines{ 5 };

	SourceMap source{};

	std::string line{ "test" };
	std::string text{};
	for (std::size_t i{ 0 }; i < lines; ++i)
	{
		text.append(line);
		text.push_back('\n');
	}
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	const SourceFile& file{ source.File(id) };

	for (std::size_t i{ 0 }; i < lines; ++i)
	{
		LineCol lc{ source.Locate(id, file.lineStarts[i] + 1) };

		CHECK_EQ(lc.line, i + 1);
		CHECK_EQ(lc.col, 2);
	}
}

TEST(source_map, locate_at_end_of_line)
{
	constexpr std::size_t lines{ 5 };

	SourceMap source{};

	std::string line{ "test" };
	const std::size_t lineLength{ line.size() };

	std::string text{};
	for (std::size_t i{ 0 }; i < lines; ++i)
	{
		text.append(line);
		text.push_back('\n');
	}
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	const SourceFile& file{ source.File(id) };

	for (std::size_t i{ 0 }; i < lines; ++i)
	{
		LineCol lc{ source.Locate(id, file.lineStarts[i] + lineLength - 1)};

		CHECK_EQ(lc.line, i + 1);
		CHECK_EQ(lc.col, lineLength);
	}
}

TEST(source_map, locate_at_newline)
{
	constexpr std::size_t lines{ 5 };

	SourceMap source{};

	std::string line{ "test" };
	const std::size_t lineLength{ line.size() };

	std::string text{};
	for (std::size_t i{ 0 }; i < lines; ++i)
	{
		text.append(line);
		text.push_back('\n');
	}
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	const SourceFile& file{ source.File(id) };

	for (std::size_t i{ 0 }; i < lines; ++i)
	{
		LineCol lc{ source.Locate(id, file.lineStarts[i] + lineLength) };

		CHECK_EQ(lc.line, i + 1);
		CHECK_EQ(lc.col, lineLength + 1);
	}
}

TEST(source_map, locate_size_with_newline)
{
	SourceMap source{};

	std::string text{ "test file\n" };
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	LineCol lc{ source.Locate(id, text.size()) };

	CHECK_EQ(lc.line, 2);
	CHECK_EQ(lc.col, 1);
}

TEST(source_map, locate_size_without_newline)
{
	SourceMap source{};

	std::string text{ "test file" };
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	LineCol lc{ source.Locate(id, text.size()) };

	CHECK_EQ(lc.line, 1);
	CHECK_EQ(lc.col, text.size() + 1);
}

TEST(source_map, locate_only_newlines)
{
	constexpr std::size_t lines{ 5 };

	SourceMap source{};

	std::string text(lines, '\n');
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	const SourceFile& file{ source.File(id) };

	for (std::size_t i{ 0 }; i < lines; ++i)
	{
		LineCol lc{ source.Locate(id, file.lineStarts[i]) };

		CHECK_EQ(lc.line, i + 1);
		CHECK_EQ(lc.col, 1);
	}
}

TEST(source_map, carriage_return_belongs_to_previous_line)
{
	SourceMap source{};

	std::string text{ "test\r" };
	const std::size_t carriageOffset{ text.size() - 1 };
	text.push_back('\n');
	const std::size_t newlineOffset{ text.size() - 1 };
	text.append("file");
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	LineCol lcCarriage{ source.Locate(id, carriageOffset) };

	CHECK_EQ(lcCarriage.line, 1);
	CHECK_EQ(lcCarriage.col, carriageOffset + 1);

	LineCol lcNewline{ source.Locate(id, newlineOffset) };

	CHECK_EQ(lcNewline.line, 1);
	CHECK_EQ(lcNewline.col, newlineOffset + 1);

	LineCol lcNextLine{ source.Locate(id, newlineOffset + 1) };

	CHECK_EQ(lcNextLine.line, 2);
	CHECK_EQ(lcNextLine.col, 1);
}

TEST(source_map, carriage_return_line_starts)
{
	constexpr std::size_t lines{ 5 };

	SourceMap source{};

	std::string line{ "test\r" };
	std::string text{};
	for (std::size_t i{ 0 }; i < lines; ++i)
	{
		text.append(line);
		text.push_back('\n');
	}
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	const SourceFile& file{ source.File(id) };

	for (std::size_t i{ 0 }; i < file.lineStarts.size(); ++i)
	{
		LineCol lc{ source.Locate(id, file.lineStarts[i]) };

		CHECK_EQ(lc.line, i + 1);
		CHECK_EQ(lc.col, 1);
	}
}

TEST(source_map, lone_carriage_return_is_not_line_break)
{
	SourceMap source{};

	std::string text{ "test\rfile" };
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	const SourceFile& file{ source.File(id) };

	CHECK_EQ(file.lineStarts.size(), 1);

	LineCol lcEnd{ source.Locate(id, text.size()) };

	CHECK_EQ(lcEnd.line, 1);
	CHECK_EQ(lcEnd.col, text.size() + 1);
}

TEST(source_map, ten_thousand_lines_line_starts)
{
	constexpr std::size_t lines{ 10'000 };

	SourceMap source{};

	std::string line{ "test" };
	std::string text{};
	for (std::size_t i{ 0 }; i < lines; ++i)
	{
		text.append(line);
		if (i + 1 < lines) text.push_back('\n');
	}
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	const SourceFile& file{ source.File(id) };

	for (std::size_t i{ 0 }; i < file.lineStarts.size(); ++i)
	{
		LineCol lc{ source.Locate(id, file.lineStarts[i]) };

		CHECK_EQ(lc.line, i + 1);
		CHECK_EQ(lc.col, 1);
	}
}

TEST(source_map, one_hundred_thousand_char_line)
{
	constexpr std::size_t lineLength{ 100'000 };

	SourceMap source{};

	std::string text(lineLength, 'a');
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	for (std::size_t offset{ 0 }; offset < lineLength; ++offset)
	{
		LineCol lc{ source.Locate(id, offset) };

		CHECK_EQ(lc.line, 1);
		CHECK_EQ(lc.col, offset + 1);
	}
}

// Columns are characters

TEST(source_map, column_after_two_byte_char)
{
	SourceMap source{};

	std::string text{ "étest" };
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	LineCol lc{ source.Locate(id, 1) };

	CHECK_EQ(lc.line, 1);
	CHECK_EQ(lc.col, 2);
}

TEST(source_map, column_after_three_byte_char)
{
	SourceMap source{};

	std::string text{ "€test" };
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	LineCol lc{ source.Locate(id, 1) };

	CHECK_EQ(lc.line, 1);
	CHECK_EQ(lc.col, 2);
}

TEST(source_map, tab_is_one_column)
{
	SourceMap source{};

	std::string text{ "\ttest" };
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	LineCol lc{ source.Locate(id, 1) };

	CHECK_EQ(lc.line, 1);
	CHECK_EQ(lc.col, 2);
}

// LineText

TEST(source_map, each_line_comes_back_without_terminator)
{
	constexpr std::size_t lines{ 5 };

	SourceMap source{};

	std::string line{ "test" };
	std::string text{};
	for (std::size_t i{ 0 }; i < lines; ++i)
	{
		text.append(line);
		text.push_back('\n');
	}
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	for (std::size_t i{ 1 }; i <= lines; ++i)
	{
		std::string_view lineText{ source.LineText(id, i) };

		CHECK_TEXT_EQ(line, lineText);
		CHECK(lineText.back() != '\n');
	}
}

TEST(source_map, trailing_carriage_return_trimmed)
{
	constexpr std::size_t lines{ 5 };

	SourceMap source{};

	std::string line{ "test" };
	std::string text{};
	for (std::size_t i{ 0 }; i < lines; ++i)
	{
		text.append(line);
		text.append("\r\n");
	}
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	for (std::size_t i{ 1 }; i <= lines; ++i)
	{
		std::string_view lineText{ source.LineText(id, i) };

		CHECK_TEXT_EQ(line, lineText);
		CHECK(lineText.back() != '\n');
		CHECK(lineText.back() != '\r');
	}
}

TEST(source_map, middle_carriage_return_kept)
{
	constexpr std::size_t lines{ 5 };

	SourceMap source{};

	std::string line{ "test\r" };
	const std::size_t carriageIndex{ line.size() - 1 };
	line.append("file");
	std::string text{};
	for (std::size_t i{ 0 }; i < lines; ++i)
	{
		text.append(line);
		text.push_back('\n');
	}
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	for (std::size_t i{ 1 }; i <= lines; ++i)
	{
		std::string_view lineText{ source.LineText(id, i) };

		CHECK_TEXT_EQ(line, lineText);
		CHECK_EQ(lineText[carriageIndex], '\r');
	}
}

TEST(source_map, empty_line_returns_empty_view)
{
	constexpr std::size_t lines{ 5 };

	SourceMap source{};

	std::string text(lines, '\n');
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	for (std::size_t i{ 1 }; i <= lines; ++i)
	{
		std::string_view lineText{ source.LineText(id, i) };

		CHECK(lineText.empty());
	}
}

TEST(source_map, last_line_without_newline_returned_in_full)
{
	constexpr std::size_t lines{ 5 };

	SourceMap source{};

	std::string line{ "test" };
	std::string text{};
	for (std::size_t i{ 0 }; i < lines; ++i)
	{
		text.append(line);
		if (i + 1 < lines) text.push_back('\n');
	}
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	std::string_view lineText{ source.LineText(id, lines) };

	CHECK_TEXT_EQ(line, lineText);
}

TEST(source_map, line_containing_null_returned_with_full_length)
{
	constexpr std::size_t lines{ 5 };

	SourceMap source{};

	std::string line{ "te\0", 3 };
	const std::size_t nullOffset{ line.size() - 1 };
	line.append("st");
	std::string text{};
	for (std::size_t i{ 0 }; i < lines; ++i)
	{
		text.append(line);
		text.push_back('\n');
	}
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	for (std::size_t i{ 1 }; i <= lines; ++i)
	{
		std::string_view lineText{ source.LineText(id, i) };

		CHECK_TEXT_EQ(line, lineText);
		CHECK_EQ(lineText[nullOffset], '\0');
	}
}

TEST(source_map, line_with_only_spaces_keeps_spaces)
{
	constexpr std::size_t lines{ 5 };

	SourceMap source{};

	std::string line(5, ' ');
	std::string text{};
	for (std::size_t i{ 0 }; i < lines; ++i)
	{
		text.append(line);
		text.push_back('\n');
	}
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	for (std::size_t i{ 1 }; i <= lines; ++i)
	{
		std::string_view lineText{ source.LineText(id, i) };

		CHECK_EQ(lineText, line);
	}
}

TEST(source_map, view_remains_valid_after_adding_files)
{
	constexpr std::size_t filesAdded{ 10 };

	SourceMap source{};

	std::string text{ "test file" };
	std::string path{ "test.crimp" };

	FileId id{ source.Add(path, text) };

	std::string_view view{ source.LineText(id, 1) };

	for (std::size_t i{ 1 }; i < filesAdded; ++i)
	{
		source.Add(path, text);
	}

	CHECK_TEXT_EQ(text, view);
}