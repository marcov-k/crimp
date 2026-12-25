#include "../framework/test.h"

#include "diagnostics/diagnostics.h"

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <format>
#include <string>
#include <string_view>

namespace
{
	std::string_view GetLabel(Severity s)
	{
		switch (s)
		{
		case Severity::Error: return "error";
		case Severity::Warning: return "warning";
		case Severity::Note: return "note";
		}

		return "error";
	}

	std::string ExpandTabs(std::string_view s)
	{
		std::string out;
		for (char c : s)
		{
			if (c == '\t')
			{
				out.append(4, ' ');
			}
			else
			{
				out.push_back(static_cast<char>(c));
			}
		}

		return out;
	}

	std::size_t DisplayCol(std::string_view line, std::size_t byteOff)
	{
		std::size_t col{ 0 };
		for (std::size_t i{ 0 }; i < byteOff && i < line.size(); ++i)
		{
			unsigned char c{ static_cast<unsigned char>(line[i]) };
			if (c == '\t')
			{
				col += 4;
			}
			else if ((c & 0xC0) != 0x80) ++col;
			if (i + 1 == byteOff && i + 1 < line.size() && line[i] == '\t') col += 3;
		}
		return col;
	}

	void AppendCaretLine(std::string& expect, std::size_t line, std::size_t col, std::size_t count)
	{
		std::size_t lineDigits{ static_cast<std::size_t>(std::log10(line)) + 1 };

		expect.append(lineDigits + 2, ' ');
		expect.append("| ");
		expect.append(col, ' ');
		expect.push_back('^');
		expect.append(count - 1, '~');
		expect.push_back('\n');
	}

	std::string FormatExpectedDiagnostic(const SourceMap& source, FileId id, std::string_view msg, Severity severity, std::size_t start, std::size_t end)
	{
		const SourceFile& file{ source.File(id) };
		std::string_view path{ file.path };
		LineCol lc{ source.Locate(id, start) };
		std::string_view lineText{ source.LineText(id, lc.line) };
		std::size_t lineBegin{ file.lineStarts[lc.line - 1] };
		std::size_t b{ start - lineBegin };
		std::size_t e{ end > start ? end - lineBegin : b + 1 };
		if (e > lineText.size()) e = lineText.size();

		std::string expect{ std::format("{}:{}:{}: {}: {}\n {} | {}", path, lc.line, lc.col, GetLabel(severity), msg, lc.line, ExpandTabs(lineText))};

		std::size_t caretStart{ DisplayCol(lineText, b) };
		std::size_t caretEnd{ DisplayCol(lineText, e) };
		std::size_t width{ caretEnd > caretStart ? caretEnd - caretStart : 1 };
		expect.push_back('\n');

		AppendCaretLine(expect, lc.line, caretStart, width);

		return expect;
	}
}

// Container

TEST(diagnostics, fresh_container)
{
	Diagnostics diag{};

	CHECK(!diag.HasErrors());
	CHECK_EQ(diag.ErrorCount(), 0);
	CHECK(diag.All().empty());
	CHECK(!diag.LimitReached());
}

TEST(diagnostics, errors_sets_and_increments)
{
	Diagnostics diag{};

	diag.Error({}, "test");

	CHECK(diag.HasErrors());
	CHECK_EQ(diag.ErrorCount(), 1);
}

TEST(diagnostics, warning_does_not_set_has_errors)
{
	Diagnostics diag{};

	diag.Warning({}, "test");

	CHECK(!diag.HasErrors());
	CHECK_EQ(diag.ErrorCount(), 0);
	CHECK_EQ(diag.All().size(), 1);
}

TEST(diagnostics, note_severity_is_not_error)
{
	Diagnostics diag{};

	Diagnostic note{ .severity = Severity::Note };
	diag.Emit(note);

	CHECK(!diag.HasErrors());
	CHECK_EQ(diag.ErrorCount(), 0);
	CHECK_EQ(diag.All().size(), 1);
}

TEST(diagnostics, limit_reached_at_default)
{
	constexpr std::size_t limit{ 20 };

	Diagnostics diag{};

	for (std::size_t i{ 0 }; i < limit; ++i)
	{
		diag.Error({}, "test");
	}

	CHECK(diag.LimitReached());
}

TEST(diagnostics, limit_reached_at_custom_one)
{
	constexpr std::size_t limit{ 1 };

	Diagnostics diag{ limit };

	diag.Error({}, "test");

	CHECK(diag.LimitReached());
}

TEST(diagnostics, limit_reached_at_custom_one_hundred)
{
	constexpr std::size_t limit{ 100 };

	Diagnostics diag{ limit };

	for (std::size_t i{ 0 }; i < limit; ++i)
	{
		diag.Error({}, "test");
	}

	CHECK(diag.LimitReached());
}

TEST(diagnostics, warnings_do_not_count_towards_limit)
{
	constexpr std::size_t limit{ 1 };

	Diagnostics diag{ limit };

	diag.Warning({}, "test");

	CHECK(!diag.LimitReached());
}

TEST(diagnostics, notes_do_not_count_towards_limit)
{
	constexpr std::size_t limit{ 1 };

	Diagnostics diag{ limit };

	Diagnostic note{ .severity = Severity::Note };
	diag.Emit(note);

	CHECK(!diag.LimitReached());
}

TEST(diagnostics, emit_stores_after_limit_reached)
{
	constexpr std::size_t limit{ 1 };

	Diagnostics diag{ limit };

	for (std::size_t i{ 0 }; i < limit + 1; ++i)
	{
		diag.Error({}, "test");
		diag.Warning({}, "test");
	}

	CHECK_EQ(diag.ErrorCount(), 1);
	CHECK_EQ(diag.All().size(), 3);
}

TEST(diagnostics, order_preserved_over_one_hundred_emissions)
{
	constexpr std::size_t emits{ 100 };

	Diagnostics diag{};
	
	std::string msgBase{ "test" };

	for (std::size_t i{ 0 }; i < emits; ++i)
	{
		diag.Emit({ Severity::Warning, {}, msgBase + std::to_string(i) });
	}

	for (std::size_t i{ 0 }; i < emits; ++i)
	{
		std::string_view diagMsg{ diag.All()[i].message };
		
		CHECK_TEXT_EQ(msgBase + std::to_string(i), diagMsg);
	}
}

TEST(diagnostics, diagnostics_stored_unchanged)
{
	Diagnostics diag{};

	Note note{ .span = { .file = 1, .begin = 8, .end = 20 }, .message = "test note" };
	Diagnostic warning{ .severity = Severity::Warning, .span = { .file = 1, .begin = 3, .end = 10 },
		.message = "test warning", .notes = { note } };

	diag.Emit(warning);

	const Diagnostic& emitted{ diag.All()[0] };

	CHECK_EQ(warning.severity, emitted.severity);
	CHECK_EQ(warning.span.file, emitted.span.file);
	CHECK_EQ(warning.span.begin, emitted.span.begin);
	CHECK_EQ(warning.span.end, emitted.span.end);
	CHECK_TEXT_EQ(warning.message, emitted.message);
	CHECK_EQ(warning.notes.size(), emitted.notes.size());
	CHECK_EQ(warning.notes[0].span.file, emitted.notes[0].span.file);
	CHECK_EQ(warning.notes[0].span.begin, emitted.notes[0].span.begin);
	CHECK_EQ(warning.notes[0].span.end, emitted.notes[0].span.end);
	CHECK_TEXT_EQ(warning.notes[0].message, emitted.notes[0].message);
}

TEST(diagnostics, all_returns_same_list_across_calls)
{
	Diagnostics diag{};

	diag.Error({}, "test");

	std::uintptr_t ptr1{ reinterpret_cast<std::uintptr_t>(diag.All().data()) };
	std::uintptr_t ptr2{ reinterpret_cast<std::uintptr_t>(diag.All().data()) };

	CHECK_EQ(ptr1, ptr2);
}

// RenderAllDiagnostics

TEST(diagnostics, index_zero_returns_all_in_order)
{
	SourceMap source{};
	source.Add("test.crimp", "");

	Diagnostics diag{};

	std::string msg1{ "error 1" };
	std::string msg2{ "error 2" };

	diag.Error({ 0 , 0, 0 }, msg1);
	diag.Error({ 0, 0, 0 }, msg2);

	std::string expect{ Render(source, diag.All()[0]) + Render(source, diag.All()[1]) };
	std::string render{ RenderAllDiagnostics(source, diag, 0) };

	CHECK_EQ(render, expect);
}

TEST(diagnostics, count_index_renders_empty)
{
	constexpr std::size_t count{ 5 };

	SourceMap source{};
	source.Add("test.crimp", "");

	Diagnostics diag{};

	for (std::size_t i{ 0 }; i < count; ++i)
	{
		diag.Error({ 0, 0, 0 }, "error");
	}

	std::string render{ RenderAllDiagnostics(source, diag, count) };

	CHECK(render.empty());
}

TEST(diagnostics, middle_index_renders_later_errors_only)
{
	constexpr std::size_t count{ 5 };
	constexpr std::size_t checkStart{ 2 };
	const std::string msgBase{ "error " };

	SourceMap source{};
	source.Add("test.crimp", "");

	Diagnostics diag{};

	for (std::size_t i{ 0 }; i < count; ++i)
	{
		diag.Error({ 0, 0, 0 }, msgBase + std::to_string(i));
	}

	std::string expect{};
	for (std::size_t i{ checkStart }; i < count; ++i)
	{
		expect.append(Render(source, diag.All()[i]));
	}

	std::string render{ RenderAllDiagnostics(source, diag, checkStart) };

	CHECK_EQ(render, expect);
}

TEST(diagnostics, index_past_range_renders_empty)
{
	constexpr std::size_t count{ 5 };

	SourceMap source{};
	source.Add("test.crimp", "");

	Diagnostics diag{};

	for (std::size_t i{ 0 }; i < count; ++i)
	{
		diag.Error({ 0, 0, 0 }, "error");
	}

	std::string render{ RenderAllDiagnostics(source, diag, count + 1) };

	CHECK(render.empty());
}

TEST(diagnostics, zero_diagnostics_renders_empty)
{
	SourceMap source{};
	source.Add("test.crimp", "");

	Diagnostics diag{};

	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK(render.empty());
}

// Rendering basics

TEST(diagnostics, render_header_format)
{
	const std::string msg{ "test error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	const std::size_t start{ 0 };
	std::string sourceText{ "test" };
	const std::size_t end{ sourceText.size() - 1 };
	sourceText.append(" file");

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

TEST(diagnostics, render_error_label)
{
	SourceMap source{};
	source.Add("test.crimp", "");

	Diagnostics diag{};

	Diagnostic error{ .severity = Severity::Error, .span = { 0, 0, 0 }, .message = "" };
	diag.Emit(error);

	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_CONTAINS(render, GetLabel(Severity::Error));
}

TEST(diagnostics, render_warning_label)
{
	SourceMap source{};
	source.Add("test.crimp", "");

	Diagnostics diag{};

	Diagnostic warning{ .severity = Severity::Warning, .span = { 0, 0, 0 }, .message = "" };
	diag.Emit(warning);

	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_CONTAINS(render, GetLabel(Severity::Warning));
}

TEST(diagnostics, render_note_label)
{
	SourceMap source{};
	source.Add("test.crimp", "");

	Diagnostics diag{};

	Diagnostic note{ .severity = Severity::Note, .span = { 0, 0, 0 }, .message = "" };
	diag.Emit(note);

	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_CONTAINS(render, GetLabel(Severity::Note));
}

TEST(diagnostics, one_char_span_gives_one_caret)
{
	const std::string msg{ "test error" };

	SourceMap source{};
	
	const std::string sourcePath{ "test.crimp" };
	const std::string sourceText{ "test file" };
	const std::size_t start{ 1 };
	const std::size_t end{ 2 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

TEST(diagnostics, multi_char_span_gives_caret_plus_tildes)
{
	const std::string msg{ "test error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	const std::size_t start{ 1 };
	const std::string sourceText{ "test file" };
	const std::size_t end{ sourceText.size() - 1 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

TEST(diagnostics, gutter_width_at_nine_lines)
{
	constexpr std::size_t lines{ 9 };
	const std::string line{ "test line" };
	const std::size_t lineLength{ line.size() + 1 };
	const std::string msg{ "test error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	std::string sourceText{};
	for (std::size_t i{ 0 }; i < lines; ++i)
	{
		sourceText.append(line);
		if (i + 1 < lines) sourceText.push_back('\n');
	}
	const std::size_t start{ lineLength * (lines - 1) };
	const std::size_t end{ start + 1 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

TEST(diagnostics, gutter_width_at_ten_lines)
{
	constexpr std::size_t lines{ 10 };
	const std::string line{ "test line" };
	const std::size_t lineLength{ line.size() + 1 };
	const std::string msg{ "test error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	std::string sourceText{};
	for (std::size_t i{ 0 }; i < lines; ++i)
	{
		sourceText.append(line);
		if (i + 1 < lines) sourceText.push_back('\n');
	}
	const std::size_t start{ lineLength * (lines - 1) };
	const std::size_t end{ start + 1 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

TEST(diagnostics, gutter_width_at_ninety_nine_lines)
{
	constexpr std::size_t lines{ 99 };
	const std::string line{ "test line" };
	const std::size_t lineLength{ line.size() + 1 };
	const std::string msg{ "test error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	std::string sourceText{};
	for (std::size_t i{ 0 }; i < lines; ++i)
	{
		sourceText.append(line);
		if (i + 1 < lines) sourceText.push_back('\n');
	}
	const std::size_t start{ lineLength * (lines - 1) };
	const std::size_t end{ start + 1 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

TEST(diagnostics, gutter_width_at_one_hundred_lines)
{
	constexpr std::size_t lines{ 100 };
	const std::string line{ "test line" };
	const std::size_t lineLength{ line.size() + 1 };
	const std::string msg{ "test error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	std::string sourceText{};
	for (std::size_t i{ 0 }; i < lines; ++i)
	{
		sourceText.append(line);
		if (i + 1 < lines) sourceText.push_back('\n');
	}
	const std::size_t start{ lineLength * (lines - 1) };
	const std::size_t end{ start + 1 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

TEST(diagnostics, gutter_width_at_one_thousand_lines)
{
	constexpr std::size_t lines{ 1000 };
	const std::string line{ "test line" };
	const std::size_t lineLength{ line.size() + 1 };
	const std::string msg{ "test error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	std::string sourceText{};
	for (std::size_t i{ 0 }; i < lines; ++i)
	{
		sourceText.append(line);
		if (i + 1 < lines) sourceText.push_back('\n');
	}
	const std::size_t start{ lineLength * (lines - 1) };
	const std::size_t end{ start + 1 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

// Rendering zero-width and boundaries

TEST(diagnostics, zero_width_in_middle_gives_one_caret)
{
	const std::string msg{ "test error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	std::string sourceText{ "test" };
	const std::size_t start{ sourceText.size() };
	const std::size_t end{ start };
	sourceText.append(" file");

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

TEST(diagnostics, zero_width_at_end_puts_caret_one_past_last_column)
{
	const std::string msg{ "test error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	const std::string sourceText{ "test file" };
	const std::size_t start{ sourceText.size() };
	const std::size_t end{ start };
	
	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

TEST(diagnostics, zero_width_at_start_of_file)
{
	const std::string msg{ "test error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	const std::string line1{ "test" };
	const std::string line2{ "file" };
	const std::string sourceText{ line1 + '\n' + line2 };
	const std::size_t start{ 0 };
	const std::size_t end{ start };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

TEST(diagnostics, span_at_exact_end_of_file_without_newline)
{
	const std::string msg{ "test error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	const std::string sourceText{ "test file" };
	const std::size_t start{ sourceText.size() - 1 };
	const std::size_t end{ start + 1 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

TEST(diagnostics, span_at_exact_end_of_file_with_newline)
{
	const std::string msg{ "test error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	const std::string sourceText{ "test file" }; // will have newline appended when added to SourceMap
	const std::size_t start{ sourceText.size() };
	const std::size_t end{ start + 1 };

	FileId id{ source.Add(sourcePath, sourceText + '\n')};

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

TEST(diagnostics, span_at_exact_start_and_end_of_line)
{
	const std::string msg{ "test error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	const std::string line1{ "test" };
	const std::string line2{ "file" };
	const std::string sourceText{ line1 + '\n' + line2 };
	const std::size_t start{ 0 };
	const std::size_t end{ 2 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

TEST(diagnostics, span_on_empty_line)
{
	const std::string msg{ "test error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	const std::string sourceText{ "\nfile" };
	const std::size_t start{ 0 };
	const std::size_t end{ 0 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

TEST(diagnostics, span_on_line_of_only_whitespace)
{
	const std::string msg{ "test error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	const std::string line1{ "     " };
	const std::string line2{ "test file" };
	const std::string sourceText{ line1 + '\n' + line2 };
	const std::size_t start{ 0 };
	const std::size_t end{ 2 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

TEST(diagnostics, span_covering_whole_line)
{
	const std::string msg{ "test error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	const std::string line1{ "test" };
	const std::string line2{ "file" };
	const std::string sourceText{ line1 + '\n' + line2 };
	const std::size_t start{ 0 };
	const std::size_t end{ line1.size() - 1 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

// Rendering multi-line and wide

TEST(diagnostics, span_crossing_two_lines_clamped_to_first)
{
	const std::string msg{ "test error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	const std::string sourceText{ "test\nfile" };
	const std::size_t start{ 0 };
	const std::size_t end{ sourceText.size() - 1 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

TEST(diagnostics, five_hundred_char_line_rendered_in_full)
{
	const std::string msg{ "test error" };
	
	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	const std::string sourceText(500, 'a');
	const std::size_t start{ 100 };
	const std::size_t end{ sourceText.size() - 1 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

TEST(diagnostics, span_with_end_beyond_line_is_clamped)
{
	const std::string msg{ "test error" };
	
	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	std::string sourceText{ "test " };
	const std::size_t start{ sourceText.size() };
	sourceText.append("file");
	const std::size_t end{ sourceText.size() + 2 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

// Tabs

TEST(diagnostics, tab_before_span_aligns_caret)
{
	const std::string msg{ "test error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	const std::string sourceText{ "\ttest file" };
	const std::size_t start{ 1 };
	const std::size_t end{ sourceText.size() - 1 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

TEST(diagnostics, tab_inside_span_widens_tildes)
{
	const std::string msg{ "test error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	const std::string sourceText{ "test\tfile" };
	const std::size_t start{ 0 };
	const std::size_t end{ sourceText.size() - 1 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

TEST(diagnostics, displayed_line_has_tabs_expanded)
{
	const std::string msg{ "test error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	const std::string sourceText{ "test\tfile" };
	const std::size_t start{ 0 };
	const std::size_t end{ sourceText.size() - 1 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ "test    file" };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_CONTAINS(render, expect);
}

TEST(diagnostics, tab_as_first_character)
{
	const std::string msg{ "test error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	const std::string sourceText{ "\ttest file" };
	const std::size_t start{ 0 };
	const std::size_t end{ sourceText.size() - 1 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

TEST(diagnostics, line_of_only_tabs)
{
	const std::string msg{ "test error" };
	
	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	const std::string sourceText(5, '\t');
	const std::size_t start{ 0 };
	const std::size_t end{ sourceText.size() - 1 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

TEST(diagnostics, mixed_tabs_and_spaces_before_span)
{
	const std::string msg{ "test error" };
	
	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	std::string sourceText{ " \t  \t\t " };
	const std::size_t start{ sourceText.size() };
	sourceText.append("test file");
	const std::size_t end{ sourceText.size() - 1 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

// UTF-8

TEST(diagnostics, two_byte_char_before_span)
{
	const std::string msg{ "test error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	std::string sourceText{ "é" };
	const std::size_t start{ sourceText.size() };
	sourceText.append("test file");
	const std::size_t end{ sourceText.size() - 1 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

TEST(diagnostics, three_byte_char_before_span)
{
	const std::string msg{ "test error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	std::string sourceText{ "€" };
	const std::size_t start{ sourceText.size() };
	sourceText.append("test file");
	const std::size_t end{ sourceText.size() - 1 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

TEST(diagnostics, multi_byte_char_in_span)
{
	const std::string msg{ "test error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	const std::string sourceText{ "t€st file" };
	const std::size_t start{ 0 };
	const std::size_t end{ sourceText.size() - 1 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

TEST(diagnostics, span_starting_on_continuation_byte)
{
	const std::string msg{ "test error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	const std::string sourceText{ "étest file" };
	const std::size_t start{ 1 };
	const std::size_t end{ sourceText.size() - 1 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

// Line endings and BOM

TEST(diagnostics, crlf_file_renders_with_no_carriage_return)
{
	const std::string msg{ "test error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	std::string sourceText{ "test" };
	const std::size_t start{ 0 };
	const std::size_t end{ sourceText.size() - 1 };
	sourceText.append("\r\nfile");

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

TEST(diagnostics, bom_file_gives_correct_line_and_column)
{
	const std::string msg{ "test error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	std::string sourceText{ "\xEF\xBB\xBFtest\nf" };
	const std::size_t start{ sourceText.size() };
	sourceText.append("ile");
	const std::size_t end{ sourceText.size() - 1 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

TEST(diagnostics, diagnostic_on_first_line_after_bom_is_column_one)
{
	const std::string msg{ "test error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	std::string sourceText{ "\xEF\xBB\xBF" };
	const std::size_t start{ sourceText.size() };
	sourceText.append("test");
	const std::size_t end{ sourceText.size() - 1 };
	sourceText.append("\nfile");

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);

	LineCol lc{ source.Locate(id, start) };

	std::string columnSubstr{ std::format("{}:{}:{}:", sourcePath, lc.line, lc.col) };

	CHECK_CONTAINS(render, columnSubstr);
}

// Notes

TEST(diagnostics, note_appears_after_its_parent_with_label)
{
	const std::string errorMsg{ "test error" };
	const std::string noteMsg{ "test note" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	std::string sourceText{ "test" };
	const std::size_t noteStart{ 0 };
	const std::size_t noteEnd{ sourceText.size() - 1 };
	sourceText.push_back('\n');
	const std::size_t errorStart{ sourceText.size() };
	sourceText.append("file");
	const std::size_t errorEnd{ sourceText.size() - 1 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	Note note{ .span = { id, noteStart, noteEnd }, .message = noteMsg };
	Diagnostic error{ .severity = Severity::Error, .span = { id, errorStart, errorEnd }, .message = errorMsg, .notes = { note } };
	diag.Emit(error);

	std::string expect{ FormatExpectedDiagnostic(source, id, errorMsg, Severity::Error, errorStart, errorEnd) +
		FormatExpectedDiagnostic(source, id, noteMsg, Severity::Note, noteStart, noteEnd) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

TEST(diagnostics, two_notes_in_order)
{
	const std::string errorMsg{ "test error" };
	const std::string note1Msg{ "test note 1" };
	const std::string note2Msg{ "test note 2" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	std::string sourceText{ "long" };
	const std::size_t note1Start{ 0 };
	const std::size_t note1End{ sourceText.size() - 1 };
	sourceText.push_back('\n');
	const std::size_t note2Start{ sourceText.size() };
	sourceText.append("test");
	const std::size_t note2End{ sourceText.size() - 1 };
	sourceText.push_back('\n');
	const std::size_t errorStart{ sourceText.size() };
	sourceText.append("file");
	const std::size_t errorEnd{ sourceText.size() - 1 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	Note note1{ .span = { id, note1Start, note1End }, .message = note1Msg };
	Note note2{ .span = { id, note2Start, note2End }, .message = note2Msg };
	Diagnostic error{ .severity = Severity::Error, .span = { id, errorStart, errorEnd }, .message = errorMsg, .notes = { note1, note2 } };
	diag.Emit(error);

	std::string expect
	{
		FormatExpectedDiagnostic(source, id, errorMsg, Severity::Error, errorStart, errorEnd) +
		FormatExpectedDiagnostic(source, id, note1Msg, Severity::Note, note1Start, note1End) +
		FormatExpectedDiagnostic(source, id, note2Msg, Severity::Note, note2Start, note2End)
	};
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

TEST(diagnostics, note_in_different_file)
{
	const std::string errorMsg{ "test error" };
	const std::string noteMsg{ "test note" };

	SourceMap source{};

	const std::string errorSourcePath{ "test1.crimp" };
	const std::string errorSourceText{ "test file 1" };
	const std::size_t errorStart{ 0 };
	const std::size_t errorEnd{ errorSourceText.size() - 1 };
	FileId errorId{ source.Add(errorSourcePath, errorSourceText) };

	const std::string noteSourcePath{ "test2.crimp" };
	const std::string noteSourceText{ "test file 2" };
	const std::size_t noteStart{ 0 };
	const std::size_t noteEnd{ noteSourceText.size() - 1 };
	FileId noteId{ source.Add(noteSourcePath, noteSourceText) };

	Diagnostics diag{};

	Note note{ .span = { noteId, noteStart, noteEnd }, .message = noteMsg };
	Diagnostic error{ .severity = Severity::Error, .span = { errorId, errorStart, errorEnd }, .message = errorMsg, .notes = { note } };
	diag.Emit(error);

	std::string expect{ FormatExpectedDiagnostic(source, errorId, errorMsg, Severity::Error, errorStart, errorEnd) +
		FormatExpectedDiagnostic(source, noteId, noteMsg, Severity::Note, noteStart, noteEnd) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

TEST(diagnostics, note_with_zero_width_span)
{
	const std::string errorMsg{ "test error" };
	const std::string noteMsg{ "test note" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	const std::string sourceText{ "test file" };
	const std::size_t noteStart{ 0 };
	const std::size_t noteEnd{ noteStart };
	const std::size_t errorStart{ 1 };
	const std::size_t errorEnd{ sourceText.size() - 1 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	Note note{ .span = { id, noteStart, noteEnd }, .message = noteMsg };
	Diagnostic error{ .severity = Severity::Error, .span = { id, errorStart, errorEnd }, .message = errorMsg, .notes = { note } };
	diag.Emit(error);

	std::string expect{ FormatExpectedDiagnostic(source, id, errorMsg, Severity::Error, errorStart, errorEnd) +
		FormatExpectedDiagnostic(source, id, noteMsg, Severity::Note, noteStart, noteEnd) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

// Content safety

TEST(diagnostics, message_containing_open_curly_brace)
{
	const std::string msg{ "test { error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	const std::string sourceText{ "test file" };
	const std::size_t start{ 0 };
	const std::size_t end{ sourceText.size() - 1 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
	CHECK_CONTAINS(render, msg);
}

TEST(diagnostics, message_containing_close_curly_brace)
{
	const std::string msg{ "test } error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	const std::string sourceText{ "test file" };
	const std::size_t start{ 0 };
	const std::size_t end{ sourceText.size() - 1 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
	CHECK_CONTAINS(render, msg);
}

TEST(diagnostics, message_containing_percent_sign)
{
	const std::string msg{ "test % error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	const std::string sourceText{ "test file" };
	const std::size_t start{ 0 };
	const std::size_t end{ sourceText.size() - 1 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
	CHECK_CONTAINS(render, msg);
}

TEST(diagnostics, message_containing_backslash)
{
	const std::string msg{ "test \\ error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	const std::string sourceText{ "test file" };
	const std::size_t start{ 0 };
	const std::size_t end{ sourceText.size() - 1 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
	CHECK_CONTAINS(render, msg);
}

TEST(diagnostics, empty_message)
{
	const std::string msg{};

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	const std::string sourceText{ "test file" };
	const std::size_t start{ 0 };
	const std::size_t end{ sourceText.size() - 1 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
}

TEST(diagnostics, message_with_newline)
{
	const std::string msg{ "test\nerror" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	const std::string sourceText{ "test file" };
	const std::size_t start{ 0 };
	const std::size_t end{ 0 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
	CHECK_CONTAINS(render, msg);
}

TEST(diagnostics, ten_thousand_character_message)
{
	const std::string msg(10'000, 'a');

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	const std::string sourceText{ "test file" };
	const std::size_t start{ 0 };
	const std::size_t end{ sourceText.size() - 1 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
	CHECK_CONTAINS(render, msg);
}

TEST(diagnostics, source_containing_null_byte)
{
	const std::string msg{ "test error" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	const std::string sourceText{ "test\0file", 9 };
	const std::size_t start{ 0 };
	const std::size_t end{ sourceText.size() - 1 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start, end }, msg);

	std::string expect{ FormatExpectedDiagnostic(source, id, msg, Severity::Error, start, end) };
	std::string render{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render, expect);
	CHECK_CONTAINS(render, sourceText);
}

// Determinism

TEST(diagnostics, rendering_twice_gives_identical_text)
{
	const std::string msg1{ "test error 1" };
	const std::string msg2{ "test error 2" };

	SourceMap source{};

	const std::string sourcePath{ "test.crimp" };
	std::string sourceText{ "test" };
	const std::size_t start1{ 0 };
	const std::size_t end1{ sourceText.size() - 1 };
	sourceText.push_back('\n');
	const std::size_t start2{ sourceText.size() };
	sourceText.append("file");
	const std::size_t end2{ sourceText.size() - 1 };

	FileId id{ source.Add(sourcePath, sourceText) };

	Diagnostics diag{};

	diag.Error({ id, start1, end1 }, msg1);
	diag.Error({ id, start2, end2 }, msg2);

	std::string render1{ RenderAllDiagnostics(source, diag) };
	std::string render2{ RenderAllDiagnostics(source, diag) };

	CHECK_EQ(render1, render2);
}