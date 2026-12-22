#include "../framework/test.h"

#include "../support/file_utils.h"
#include "../support/golden_paths.h"
#include "../support/pipeline.h"

#include "common/span.h"
#include "diagnostics/diagnostics.h"
#include "diagnostics/source_map.h"
#include "lexer/tokens.h"
#include "lexer/tokens_dump.h"

#include <cassert>
#include <chrono>
#include <cstddef>
#include <filesystem>
#include <format>
#include <string>
#include <string_view>
#include <vector>

#define CHECK_INVARIANTS(source, tokens, diagnostics) \
	do \
	{ \
		std::string crimp_src_ = (source); \
		if (crimp_src_.size() >= 3 && crimp_src_.compare(0, 3, "\xEF\xBB\xBF") == 0) \
		{ \
			crimp_src_.erase(0, 3); \
		} \
		const std::vector<Token>& crimp_toks_ = (tokens); \
		const Diagnostics& crimp_diags_ = (diagnostics); \
		REQUIRE(crimp_toks_.size() >= 1); \
		std::size_t crimp_diag_count_{ crimp_diags_.All().size() }; \
		std::size_t crimp_diag_idx_{ 0 }; \
		std::vector<Span> crimp_spans_{}; \
		for (const Token& crimp_tok_ : crimp_toks_) \
		{ \
			CHECK(crimp_tok_.span.begin <= crimp_tok_.span.end); \
			CHECK(crimp_tok_.span.begin <= crimp_src_.size()); \
			CHECK(crimp_tok_.span.end <= crimp_src_.size()); \
			if (crimp_tok_.type == TokenKind::Error) \
			{ \
				REQUIRE(crimp_diag_idx_ < crimp_diag_count_); \
				const Diagnostic& crimp_diag_{ crimp_diags_.All()[crimp_diag_idx_++] }; \
				CHECK(crimp_diag_.span.begin <= crimp_diag_.span.end); \
				CHECK_EQ(crimp_diag_.span.begin, crimp_tok_.span.begin); \
				CHECK_EQ(crimp_diag_.span.end, crimp_tok_.span.end); \
			} \
			for (const Span& crimp_span_ : crimp_spans_) \
			{ \
				bool crimp_span_start_overlaps_{ crimp_tok_.span.begin > crimp_span_.begin && crimp_tok_.span.begin < crimp_span_.end }; \
				bool crimp_span_end_overlaps_{ crimp_tok_.span.end > crimp_span_.begin && crimp_tok_.span.end < crimp_span_.end }; \
				CHECK(!crimp_span_start_overlaps_); \
				CHECK(!crimp_span_end_overlaps_); \
			} \
			crimp_spans_.push_back(crimp_tok_.span); \
		} \
		CHECK_EQ(crimp_diag_idx_, crimp_diag_count_); \
		const Token& crimp_end_tok_{ crimp_toks_.back() }; \
		CHECK_EQ(crimp_end_tok_.type, TokenKind::Eof); \
		CHECK_EQ(crimp_end_tok_.span.begin, crimp_end_tok_.span.end); \
		CHECK_EQ(crimp_end_tok_.span.begin, crimp_src_.size()); \
	} while (0)

namespace
{
	const std::filesystem::path GOLDEN_PATH{ GetGoldenDirectory() / "unit" / "lexer" };
}

// Whitespace and comments

TEST(lexer, empty_source)
{
	std::string source{};

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 1);
	CHECK_EQ(tokens[0].type, TokenKind::Eof);

	std::string expect{ std::format("1:{} Eof \"\"\n", source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, spaces_only_source)
{
	std::string source(5, ' ');

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 1);
	CHECK_EQ(tokens[0].type, TokenKind::Eof);

	std::string expect{ std::format("1:{} Eof \"\"\n", source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, tabs_only_source)
{
	std::string source(5, '\t');

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 1);
	CHECK_EQ(tokens[0].type, TokenKind::Eof);

	std::string expect{ std::format("1:{} Eof \"\"\n", source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, newlines_only_source)
{
	std::string source(5, '\n');

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 1);
	CHECK_EQ(tokens[0].type, TokenKind::Eof);

	std::string expect{ std::format("{}:1 Eof \"\"\n", source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, mixed_whitespace_source)
{
	std::string source{ "\t  \n \t\n  \t" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 1);
	CHECK_EQ(tokens[0].type, TokenKind::Eof);

	std::string expect{ "3:4 Eof \"\"\n" };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, double_slash_alone)
{
	std::string source{ "//" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 1);
	CHECK_EQ(tokens[0].type, TokenKind::Eof);

	std::string expect{ std::format("1:{} Eof \"\"\n", source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, double_slash_at_end_of_file_without_newline)
{
	std::string source{ "\n//" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 1);
	CHECK_EQ(tokens[0].type, TokenKind::Eof);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "double_slash_at_end_of_file_without_newline.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, double_slash_with_code_on_next_line)
{
	std::string source{ "//\nint x = 0;" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "double_slash_with_code_on_next_line.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, code_followed_by_double_slash_on_same_line)
{
	std::string source{ "int x = 0; //" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "code_followed_by_double_slash_on_same_line.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, triple_slash)
{
	std::string source{ "///" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 1);
	CHECK_EQ(tokens[0].type, TokenKind::Eof);

	std::string expect{ std::format("1:{} Eof \"\"\n", source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, quadruple_slash)
{
	std::string source{ "////" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 1);
	CHECK_EQ(tokens[0].type, TokenKind::Eof);

	std::string expect{ std::format("1:{} Eof \"\"\n", source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, two_slashes_with_space_are_two_slashes)
{
	std::string source{ "/ /" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 3);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "two_slashes_with_space_are_two_slashes.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, comment_containing_quotes)
{
	std::string source{ "// \"comment\"" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 1);
	CHECK_EQ(tokens[0].type, TokenKind::Eof);

	std::string expect{ std::format("1:{} Eof \"\"\n", source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, comment_containing_backslash)
{
	std::string source{ "// \\comment" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 1);
	CHECK_EQ(tokens[0].type, TokenKind::Eof);

	std::string expect{ std::format("1:{} Eof \"\"\n", source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, comment_containing_non_ascii)
{
	std::string source{ "// commént" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 1);
	CHECK_EQ(tokens[0].type, TokenKind::Eof);

	std::string expect{ std::format("1:{} Eof \"\"\n", source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, comment_containing_null_byte)
{
	std::string source{ "// c\0mment", 10 };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 1);
	CHECK_EQ(tokens[0].type, TokenKind::Eof);

	std::string expect{ std::format("1:{} Eof \"\"\n", source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, comment_ending_at_newline)
{
	std::string source{ "// comment\n" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 1);
	CHECK_EQ(tokens[0].type, TokenKind::Eof);

	std::string expect{ "2:1 Eof \"\"\n" };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, comment_ending_at_crlf)
{
	std::string source{ "// comment\r\n" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 1);
	CHECK_EQ(tokens[0].type, TokenKind::Eof);

	std::string expect{ "2:1 Eof \"\"\n" };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, comment_as_last_line_of_file_without_newline)
{
	std::string source{ "// comment" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 1);
	CHECK_EQ(tokens[0].type, TokenKind::Eof);

	std::string expect{ std::format("1:{} Eof \"\"\n", source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, one_hundred_thousand_consecutive_comment_lines)
{
	constexpr std::size_t lines{ 100'000 };

	const std::string line{ "// comment" };

	std::string source{};
	for (std::size_t i{ 0 }; i < lines; ++i)
	{
		source.append(line);
		if (i + 1 < lines) source.push_back('\n');
	}

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 1);
	CHECK_EQ(tokens[0].type, TokenKind::Eof);

	std::string expect{ std::format("{}:{} Eof \"\"\n", lines, line.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

// Indentifiers and keywords

TEST(lexer, identifier_abc)
{
	std::string source{ "abc" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::Identifier);

	std::string expect{ std::format("1:1 Identifier \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, identifier_underscore)
{
	std::string source{ "_" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::Identifier);

	std::string expect{ std::format("1:1 Identifier \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, identifier_double_underscore)
{
	std::string source{ "__" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::Identifier);

	std::string expect{ std::format("1:1 Identifier \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, identifier_x1)
{
	std::string source{ "x1" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::Identifier);

	std::string expect{ std::format("1:1 Identifier \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, identifier_a1)
{
	std::string source{ "a1" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::Identifier);

	std::string expect{ std::format("1:1 Identifier \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, identifier_A)
{
	std::string source{ "A" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::Identifier);

	std::string expect{ std::format("1:1 Identifier \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, identifier_ten_thousand_chars)
{
	std::string source(10'000, 'a');

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::Identifier);

	std::string expect{ std::format("1:1 Identifier \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, keyword_return)
{
	std::string source{ "return" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::KwReturn);

	std::string expect{ std::format("1:1 KwReturn \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, keyword_void)
{
	std::string source{ "void" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::KwVoid);

	std::string expect{ std::format("1:1 KwVoid \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, keyword_LastStatus)
{
	std::string source{ "LastStatus" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::KwLastStatus);

	std::string expect{ std::format("1:1 KwLastStatus \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, returned_counted_as_identifier)
{
	std::string source{ "returned" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::Identifier);

	std::string expect{ std::format("1:1 Identifier \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, Return_counted_as_identifier)
{
	std::string source{ "Return" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::Identifier);

	std::string expect{ std::format("1:1 Identifier \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, RETURN_counted_as_identifier)
{
	std::string source{ "RETURN" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::Identifier);

	std::string expect{ std::format("1:1 Identifier \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, voided_counted_as_identifier)
{
	std::string source{ "voided" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::Identifier);

	std::string expect{ std::format("1:1 Identifier \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, voi_counted_as_identifier)
{
	std::string source{ "voi" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::Identifier);

	std::string expect{ std::format("1:1 Identifier \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, lastStatus_counted_as_identifier)
{
	std::string source{ "lastStatus" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::Identifier);

	std::string expect{ std::format("1:1 Identifier \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, Laststatus_counted_as_identifier)
{
	std::string source{ "Laststatus" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::Identifier);

	std::string expect{ std::format("1:1 Identifier \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, return__counted_as_identifier)
{
	std::string source{ "return_" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::Identifier);

	std::string expect{ std::format("1:1 Identifier \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, _return_counted_as_identifier)
{
	std::string source{ "_return" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::Identifier);

	std::string expect{ std::format("1:1 Identifier \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, return_followed_by_semicolon)
{
	std::string source{ "return;" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 3);
	CHECK_EQ(tokens[0].type, TokenKind::KwReturn);
	CHECK_EQ(tokens[1].type, TokenKind::Semicolon);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "return_followed_by_semicolon.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, return_with_parentheses)
{
	std::string source{ "return(, void)" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "return_with_parentheses.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, return_inside_comment_is_not_keyword)
{
	std::string source{ "// return" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 1);
	CHECK_EQ(tokens[0].type, TokenKind::Eof);

	std::string expect{ std::format("1:{} Eof \"\"\n", source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, return_inside_string_is_not_keyword)
{
	std::string source{ "\"return\"" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::StringLiteral);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "return_inside_string_is_not_keyword.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

// Numbers

TEST(lexer, integer_literal_0)
{
	std::string source{ "0" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::IntLiteral);

	std::string expect{ std::format("1:1 IntLiteral \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, integer_literal_7)
{
	std::string source{ "7" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::IntLiteral);

	std::string expect{ std::format("1:1 IntLiteral \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, integer_literal_007)
{
	std::string source{ "007" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::IntLiteral);

	std::string expect{ std::format("1:1 IntLiteral \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, integer_literal_0007)
{
	std::string source{ "0007" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::IntLiteral);

	std::string expect{ std::format("1:1 IntLiteral \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, integer_literal_1234567890)
{
	std::string source{ "1234567890" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::IntLiteral);

	std::string expect{ std::format("1:1 IntLiteral \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, integer_literal_with_twenty_digits)
{
	std::string source(20, '1');

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::IntLiteral);

	std::string expect{ std::format("1:1 IntLiteral \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, integer_literal_error_12abc)
{
	std::string source{ "12abc" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "integer_literal_error_12abc.diag", existed) };
	assert(existed);
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, integer_literal_error_1a)
{
	std::string source{ "1a" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "integer_literal_error_1a.diag", existed) };
	assert(existed);
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, integer_literal_error_1_000)
{
	std::string source{ "1_000" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "integer_literal_error_1_000.diag", existed) };
	assert(existed);
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, integer_literal_error_1__)
{
	std::string source{ "1__" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "integer_literal_error_1__.diag", existed) };
	assert(existed);
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, integer_literal_error_0x10)
{
	std::string source{ "0x10" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "integer_literal_error_0x10.diag", existed) };
	assert(existed);
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, integer_literal_error_0b1)
{
	std::string source{ "0b1" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "integer_literal_error_0b1.diag", existed) };
	assert(existed);
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, integer_literal_with_period_in_middle)
{
	std::string source{ "12.5" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);
	CHECK_EQ(tokens.size(), 4);
	CHECK_EQ(tokens[0].type, TokenKind::IntLiteral);
	CHECK_EQ(tokens[1].type, TokenKind::Error);
	CHECK_EQ(tokens[2].type, TokenKind::IntLiteral);

	bool existed;
	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "integer_literal_with_period_in_middle.diag", existed) };
	assert(existed);
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, render);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "integer_literal_with_period_in_middle.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(lexer, one_plus_two_is_three_tokens)
{
	std::string source{ "1+2" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 4); // additional token for end of file
	CHECK_EQ(tokens[0].type, TokenKind::IntLiteral);
	CHECK_EQ(tokens[1].type, TokenKind::Plus);
	CHECK_EQ(tokens[2].type, TokenKind::IntLiteral);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "one_plus_two_is_three_tokens.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, one_minus_two_is_three_tokens)
{
	std::string source{ "1-2" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 4); // additional token for end of file
	CHECK_EQ(tokens[0].type, TokenKind::IntLiteral);
	CHECK_EQ(tokens[1].type, TokenKind::Minus);
	CHECK_EQ(tokens[2].type, TokenKind::IntLiteral);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "one_minus_two_is_three_tokens.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, one_times_two_is_three_tokens)
{
	std::string source{ "1*2" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 4); // additional token for end of file
	CHECK_EQ(tokens[0].type, TokenKind::IntLiteral);
	CHECK_EQ(tokens[1].type, TokenKind::Star);
	CHECK_EQ(tokens[2].type, TokenKind::IntLiteral);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "one_times_two_is_three_tokens.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, one_div_two_is_three_tokens)
{
	std::string source{ "1/2" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 4); // additional token for end of file
	CHECK_EQ(tokens[0].type, TokenKind::IntLiteral);
	CHECK_EQ(tokens[1].type, TokenKind::Slash);
	CHECK_EQ(tokens[2].type, TokenKind::IntLiteral);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "one_div_two_is_three_tokens.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, integer_before_left_paren)
{
	std::string source{ "5(" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 3);
	CHECK_EQ(tokens[0].type, TokenKind::IntLiteral);
	CHECK_EQ(tokens[1].type, TokenKind::LParen);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "integer_before_left_paren.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, integer_before_right_paren)
{
	std::string source{ "5)" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 3);
	CHECK_EQ(tokens[0].type, TokenKind::IntLiteral);
	CHECK_EQ(tokens[1].type, TokenKind::RParen);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "integer_before_right_paren.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, integer_before_semicolon)
{
	std::string source{ "5;" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 3);
	CHECK_EQ(tokens[0].type, TokenKind::IntLiteral);
	CHECK_EQ(tokens[1].type, TokenKind::Semicolon);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "integer_before_semicolon.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, integer_before_comma)
{
	std::string source{ "5," };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 3);
	CHECK_EQ(tokens[0].type, TokenKind::IntLiteral);
	CHECK_EQ(tokens[1].type, TokenKind::Comma);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "integer_before_comma.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, negative_integer_is_two_tokens)
{
	std::string source{ "-5" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 3); // additional token for end of file
	CHECK_EQ(tokens[0].type, TokenKind::Minus);
	CHECK_EQ(tokens[1].type, TokenKind::IntLiteral);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "negative_integer_is_two_tokens.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

// Strings

TEST(lexer, string_literal_empty)
{
	std::string source{ "\"\"" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::StringLiteral);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "string_literal_empty.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, string_literal_abc)
{
	std::string source{ "\"abc\"" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::StringLiteral);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "string_literal_abc.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, string_literal_with_space)
{
	std::string source{ "\"a b\"" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::StringLiteral);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "string_literal_with_space.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, string_literal_with_tab)
{
	std::string source{ "\"a\tb\"" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::StringLiteral);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "string_literal_with_tab.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, string_literal_with_non_ascii)
{
	std::string source{ "\"é\"" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::StringLiteral);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "string_literal_with_non_ascii.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, string_literal_with_ten_thousand_chars)
{
	std::string literal(10'000, 'a');
	std::string source{ '"' + literal + '"' };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::StringLiteral);

	std::string expect{ std::format("1:1 StringLiteral \"\\\"{}\\\"\"\n1:{} Eof \"\"\n", literal, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, string_literal_with_escaped_n)
{
	std::string source{ "\"\\n\"" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::StringLiteral);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "string_literal_with_escaped_n.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, string_literal_with_escaped_t)
{
	std::string source{ "\"\\t\"" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::StringLiteral);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "string_literal_with_escaped_t.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, string_literal_with_escaped_backslash)
{
	std::string source{ "\"\\\\\"" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::StringLiteral);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "string_literal_with_escaped_backslash.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, string_literal_with_escaped_quote)
{
	std::string source{ "\"\\\"\"" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::StringLiteral);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "string_literal_with_escaped_quote.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, string_literal_with_escaped_q)
{
	std::string source{ "\"\\q\"" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::StringLiteral);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "string_literal_with_escaped_q.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, string_literal_escaped_backslash_ends_at_second_quote)
{
	std::string source{ "\"\\\\\"" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::StringLiteral);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "string_literal_escaped_backslash_ends_at_second_quote.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, string_literal_with_backslash_and_quote_ends_at_third_quote)
{
	std::string source{ "\"\\\"\"" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::StringLiteral);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "string_literal_with_backslash_and_quote_ends_at_third_quote.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, lone_quote_at_end_of_file)
{
	std::string source{ "\"" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "lone_quote_at_end_of_file.diag", existed) };
	assert(existed);
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, quote_abc_at_end_of_file)
{
	std::string source{ "\"abc" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "quote_abc_at_end_of_file.diag", existed) };
	assert(existed);
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, string_literal_unterminated_followed_by_line_of_code)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "string_literal_unterminated_followed_by_line_of_code.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "string_literal_unterminated_followed_by_line_of_code.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "string_literal_unterminated_followed_by_line_of_code.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(lexer, string_literal_abc_backslash_at_end_of_file)
{
	std::string source{ "\"abc\\" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	bool existed;
	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "string_literal_abc_backslash_at_end_of_file.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "string_literal_abc_backslash_at_end_of_file.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(lexer, string_literal_abc_backslash_newline)
{
	std::string source{ "\"abc\\\n" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	bool existed;
	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "string_literal_abc_backslash_newline.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "string_literal_abc_backslash_newline.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };
	
	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(lexer, string_literal_unterminated_crlf)
{
	std::string source{ "\"abc\r\n" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	bool existed;
	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "string_literal_unterminated_crlf.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "string_literal_unterminated_crlf.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(lexer, double_slash_inside_string_is_not_comment)
{
	std::string literal{ "//" };
	std::string source{ '"' + literal + '"' };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::StringLiteral);

	std::string expect{ std::format("1:1 StringLiteral \"\\\"{}\\\"\"\n1:{} Eof \"\"\n", literal, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, two_string_literal_tokens)
{
	std::string source{ "\"a\"\"b\"" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 3);
	CHECK_EQ(tokens[0].type, TokenKind::StringLiteral);
	CHECK_EQ(tokens[1].type, TokenKind::StringLiteral);
	
	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "two_string_literal_tokens.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, string_literal_with_null_byte)
{
	std::string source{ "\"a\\0b\"" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::StringLiteral);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "string_literal_with_null_byte.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, string_literal_plus_string_literal)
{
	std::string source{ "\"a\"+\"b\"" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 4);
	CHECK_EQ(tokens[0].type, TokenKind::StringLiteral);
	CHECK_EQ(tokens[1].type, TokenKind::Plus);
	CHECK_EQ(tokens[2].type, TokenKind::StringLiteral);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "string_literal_plus_string_literal.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, f_call_with_two_string_literals)
{
	std::string source{ "f(\"a\",\"b\")" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "f_call_with_two_string_literals.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

// Punctuation and operators

TEST(lexer, semicolon_token)
{
	std::string source{ ";" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::Semicolon);

	std::string expect{ std::format("1:1 Semicolon \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, left_paren_token)
{
	std::string source{ "(" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::LParen);

	std::string expect{ std::format("1:1 LParen \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, right_paren_token)
{
	std::string source{ ")" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::RParen);

	std::string expect{ std::format("1:1 RParen \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, left_brace_token)
{
	std::string source{ "{" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::LBrace);

	std::string expect{ std::format("1:1 LBrace \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, right_brace_token)
{
	std::string source{ "}" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::RBrace);

	std::string expect{ std::format("1:1 RBrace \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, comma_token)
{
	std::string source{ "," };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::Comma);

	std::string expect{ std::format("1:1 Comma \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, assign_token)
{
	std::string source{ "=" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::Assign);

	std::string expect{ std::format("1:1 Assign \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, plus_token)
{
	std::string source{ "+" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::Plus);

	std::string expect{ std::format("1:1 Plus \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, minus_token)
{
	std::string source{ "-" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::Minus);

	std::string expect{ std::format("1:1 Minus \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, star_token)
{
	std::string source{ "*" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::Star);

	std::string expect{ std::format("1:1 Star \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, slash_token)
{
	std::string source{ "/" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::Slash);

	std::string expect{ std::format("1:1 Slash \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, double_assign_tokens)
{
	std::string source{ "==" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 3);
	CHECK_EQ(tokens[0].type, TokenKind::Assign);
	CHECK_EQ(tokens[1].type, TokenKind::Assign);

	std::string expect{ std::format("1:1 Assign \"=\"\n1:2 Assign \"=\"\n1:{} Eof \"\"\n", source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, plus_assign_tokens)
{
	std::string source{ "+=" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 3);
	CHECK_EQ(tokens[0].type, TokenKind::Plus);
	CHECK_EQ(tokens[1].type, TokenKind::Assign);

	std::string expect{ std::format("1:1 Plus \"+\"\n1:2 Assign \"=\"\n1:{} Eof \"\"\n", source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, minus_pointer_tokens)
{
	std::string source{ "->" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);
	CHECK_EQ(tokens.size(), 3);
	CHECK_EQ(tokens[0].type, TokenKind::Minus);
	CHECK_EQ(tokens[1].type, TokenKind::Error);

	bool existed;
	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "minus_pointer_tokens.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ std::format("1:1 Minus \"-\"\n1:2 Error \">\"\n1:{} Eof \"\"\n", source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(lexer, slash_star_tokens)
{
	std::string source{ "/*" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 3);
	CHECK_EQ(tokens[0].type, TokenKind::Slash);
	CHECK_EQ(tokens[1].type, TokenKind::Star);

	std::string expect{ std::format("1:1 Slash \"/\"\n1:2 Star \"*\"\n1:{} Eof \"\"\n", source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, a_slash_b_three_tokens)
{
	std::string source{ "a/b" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 4); // additional token for end of file
	CHECK_EQ(tokens[0].type, TokenKind::Identifier);
	CHECK_EQ(tokens[1].type, TokenKind::Slash);
	CHECK_EQ(tokens[2].type, TokenKind::Identifier);

	std::string expect{ std::format("1:1 Identifier \"a\"\n1:2 Slash \"/\"\n1:3 Identifier \"b\"\n1:{} Eof \"\"\n", source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, a_plus_b_minus_c)
{
	std::string source{ "a+b-c" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "a_plus_b_minus_c.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, f_a_comma_b)
{
	std::string source{ "f(a,b)" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "f_a_comma_b.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, semicolon_in_braces)
{
	std::string source{ "{;}" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 4);
	CHECK_EQ(tokens[0].type, TokenKind::LBrace);
	CHECK_EQ(tokens[1].type, TokenKind::Semicolon);
	CHECK_EQ(tokens[2].type, TokenKind::RBrace);

	std::string expect{ std::format("1:1 LBrace \"{{\"\n1:2 Semicolon \";\"\n1:3 RBrace \"}}\"\n1:{} Eof \"\"\n", source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

// Unknown characters

TEST(lexer, unknown_char_at)
{
	std::string source{ "@" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "unknown_char_at.diag", existed) };
	assert(existed);
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, unknown_char_hashtag)
{
	std::string source{ "#" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "unknown_char_hashtag.diag", existed) };
	assert(existed);
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, unknown_char_dollar)
{
	std::string source{ "$" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "unknown_char_dollar.diag", existed) };
	assert(existed);
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, unknown_char_tilde)
{
	std::string source{ "~" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "unknown_char_tilde.diag", existed) };
	assert(existed);
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, unknown_char_caret)
{
	std::string source{ "^" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "unknown_char_caret.diag", existed) };
	assert(existed);
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, unknown_char_ampersand)
{
	std::string source{ "&" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "unknown_char_ampersand.diag", existed) };
	assert(existed);
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, unknown_char_pipe)
{
	std::string source{ "|" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "unknown_char_pipe.diag", existed) };
	assert(existed);
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, unknown_char_exclamation)
{
	std::string source{ "!" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "unknown_char_exclamation.diag", existed) };
	assert(existed);
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, unknown_char_question)
{
	std::string source{ "?" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "unknown_char_question.diag", existed) };
	assert(existed);
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, unknown_char_colon)
{
	std::string source{ ":" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "unknown_char_colon.diag", existed) };
	assert(existed);
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, unknown_char_period)
{
	std::string source{ "." };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "unknown_char_period.diag", existed) };
	assert(existed);
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, unknown_char_left_bracket)
{
	std::string source{ "[" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "unknown_char_left_bracket.diag", existed) };
	assert(existed);
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, unknown_char_right_bracket)
{
	std::string source{ "]" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "unknown_char_right_bracket.diag", existed) };
	assert(existed);
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, unknown_char_left_chevron)
{
	std::string source{ "<" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "unknown_char_left_chevron.diag", existed) };
	assert(existed);
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, unknown_char_right_chevron)
{
	std::string source{ ">" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "unknown_char_right_chevron.diag", existed) };
	assert(existed);
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, unknown_char_apostrophe)
{
	std::string source{ "'" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "unknown_char_apostrophe.diag", existed) };
	assert(existed);
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, unknown_char_backslash)
{
	std::string source{ "\\" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "unknown_char_backslash.diag", existed) };
	assert(existed);
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, unknown_char_backtick)
{
	std::string source{ "`" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "unknown_char_backtick.diag", existed) };
	assert(existed);
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, unknown_two_byte_char_is_one_error)
{
	std::string source{ "é" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "unknown_two_byte_char_is_one_error.diag", existed) };
	assert(existed);
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, unknown_three_byte_char_is_one_error)
{
	std::string source{ "€" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "unknown_three_byte_char_is_one_error.diag", existed) };
	assert(existed);
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, lone_continuation_byte)
{
	std::string source{ static_cast<char>(0xA9) };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expect{std::format("test.crimp:1:1: error: encountered unknown character\n 1 | {}\n   | ^\n", static_cast<char>(0xA9))};
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, truncated_lead_byte)
{
	std::string source{ static_cast<char>(0xC3) };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expect{ std::format("test.crimp:1:1: error: encountered unknown character\n 1 | {}\n   | ^\n", static_cast<char>(0xC3)) };
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, max_byte)
{
	std::string source{ static_cast<char>(0xFF) };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expect{ std::format("test.crimp:1:1: error: encountered unknown character\n 1 | {}\n   | ^\n", static_cast<char>(0xFF)) };
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, null_byte)
{
	std::string source{ "\0", 1 };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expect{ std::format("test.crimp:1:1: error: encountered unknown character\n 1 | {}\n   | ^\n", '\0') };
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, consecutive_unknowns_give_one_error_each)
{
	std::string source{ "@`@" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 3);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "consecutive_unknowns_give_one_error_each.diag", existed) };
	assert(existed);
	std::string render{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expect, render);
}

TEST(lexer, token_lexes_correctly_after_error)
{
	std::string source{ "@;" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);
	CHECK_EQ(tokens.size(), 3);
	CHECK_EQ(tokens[0].type, TokenKind::Error);
	CHECK_EQ(tokens[1].type, TokenKind::Semicolon);

	bool existed;
	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "token_lexes_correctly_after_error.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "token_lexes_correctly_after_error.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(lexer, unknown_char_between_valid_tokens)
{
	std::string source{ ";@;" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);
	CHECK_EQ(tokens.size(), 4);
	CHECK_EQ(tokens[0].type, TokenKind::Semicolon);
	CHECK_EQ(tokens[1].type, TokenKind::Error);
	CHECK_EQ(tokens[2].type, TokenKind::Semicolon);

	bool existed;
	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "unknown_char_between_valid_tokens.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "unknown_char_between_valid_tokens.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

// Positions

TEST(lexer, line_and_column_for_several_lines)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "line_and_column_for_several_lines.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "line_and_column_for_several_lines.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, line_and_column_after_tab)
{
	std::string source{ "x\nint\ty" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ "1:1 Identifier \"x\"\n2:1 Identifier \"int\"\n2:5 Identifier \"y\"\n2:6 Eof \"\"\n" };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, line_and_column_after_multi_byte_char)
{
	std::string source{ "x\né y" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expect{ "1:1 Identifier \"x\"\n2:1 Error \"\\xc3\\xa9\"\n2:4 Identifier \"y\"\n2:5 Eof \"\"\n" };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, crlf_positions)
{
	std::string source{ "int x = 5;\r\nreturn y;" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "crlf_positions.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, bom_positions)
{
	std::string source{ "\xEF\xBB\xBFint x = 5;\nreturn y;" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "bom_positions.tokens", existed) };
	assert(existed);
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, eof_after_trailing_newline)
{
	std::string source{ "5;\n" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ "1:1 IntLiteral \"5\"\n1:2 Semicolon \";\"\n2:1 Eof \"\"\n" };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, eof_without_trailing_newline)
{
	std::string source{ "5;" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };
	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ std::format("1:1 IntLiteral \"5\"\n1:2 Semicolon \";\"\n1:{} Eof \"\"\n", source.size() + 1) };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

// Scale

TEST(lexer, one_mb_identifier)
{
	constexpr auto maxTime{ std::chrono::duration_cast<std::chrono::steady_clock::duration>(std::chrono::duration<double>(0.2)) };

	std::string source(1024 * 1024, 'a');

	Pipeline pipeline{ source };

	const auto start{ std::chrono::steady_clock::now() };

	const std::vector<Token>& tokens{ pipeline.Tokens() };

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].type, TokenKind::Identifier);

	std::string dump{ pipeline.GetTokenDump().text };

	std::chrono::duration<double> time{ std::chrono::steady_clock::now() - start };
	CHECK(time < maxTime);

	CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics());

	std::string expect{ std::format("1:1 Identifier \"{}\"\n1:{} Eof \"\"\n", source, source.size() + 1) };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, one_hundred_thousand_tokens)
{
	constexpr auto maxTime{ std::chrono::duration_cast<std::chrono::steady_clock::duration>(std::chrono::duration<double>(2.0)) };
	constexpr std::size_t tokenCount{ 100'000 };

	std::string token{ "int" };
	std::string source{};
	for (std::size_t i{ 0 }; i < tokenCount; ++i)
	{
		source.append(token);
		source.push_back('\n');
	}

	Pipeline pipeline{ source };

	const auto start{ std::chrono::steady_clock::now() };

	const std::vector<Token>& tokens{ pipeline.Tokens() };

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(tokens.size(), tokenCount + 1); // additional token for end of file

	std::string dump{ pipeline.GetTokenDump().text };

	std::chrono::duration<double> time{ std::chrono::steady_clock::now() - start };
	CHECK(time < maxTime);

	// CHECK_INVARIANTS(source, tokens, pipeline.GetDiagnostics()); // too taxing at this scale (exceeds 40+ seconds)

	std::string expect{};
	for (std::size_t i{ 0 }; i < tokenCount; ++i)
	{
		expect.append(std::format("{}:1 Identifier \"{}\"\n", i + 1, token));
	}
	expect.append(std::format("{}:1 Eof \"\"\n", tokenCount + 1));

	CHECK_TEXT_EQ(expect, dump);
}

// Token dump

TEST(lexer, empty_file_dump)
{
	std::string source{};

	Pipeline pipeline{ source };

	std::string expect{ "1:1 Eof \"\"\n" };
	std::string dump{ pipeline.GetTokenDump().text};

	CHECK_TEXT_EQ(expect, dump);
}

TEST(lexer, dump_eof_name)
{
	SourceMap source{};
	FileId id{ source.Add("test.crimp", "") };

	Token token{ .type = TokenKind::Eof, .span = { id, 0, 0 } };
	
	std::string name{ "Eof" };
	std::string dump{ DumpTokensToString(source, id, { token }) };

	CHECK_CONTAINS(dump, name);
}

TEST(lexer, dump_error_name)
{
	SourceMap source{};
	FileId id{ source.Add("test.crimp", "") };

	Token token{ .type = TokenKind::Error, .span = { id, 0, 0 } };

	std::string name{ "Error" };
	std::string dump{ DumpTokensToString(source, id, { token }) };

	CHECK_CONTAINS(dump, name);
}

TEST(lexer, dump_identifier_name)
{
	SourceMap source{};
	FileId id{ source.Add("test.crimp", "") };

	Token token{ .type = TokenKind::Identifier, .span = { id, 0, 0 } };

	std::string name{ "Identifier" };
	std::string dump{ DumpTokensToString(source, id, { token }) };

	CHECK_CONTAINS(dump, name);
}

TEST(lexer, dump_int_literal_name)
{
	SourceMap source{};
	FileId id{ source.Add("test.crimp", "") };

	Token token{ .type = TokenKind::IntLiteral, .span = { id, 0, 0 } };

	std::string name{ "IntLiteral" };
	std::string dump{ DumpTokensToString(source, id, { token }) };

	CHECK_CONTAINS(dump, name);
}

TEST(lexer, dump_string_literal_name)
{
	SourceMap source{};
	FileId id{ source.Add("test.crimp", "") };

	Token token{ .type = TokenKind::StringLiteral, .span = { id, 0, 0 } };

	std::string name{ "StringLiteral" };
	std::string dump{ DumpTokensToString(source, id, { token }) };

	CHECK_CONTAINS(dump, name);
}

TEST(lexer, dump_kw_return_name)
{
	SourceMap source{};
	FileId id{ source.Add("test.crimp", "") };

	Token token{ .type = TokenKind::KwReturn, .span = { id, 0, 0 } };

	std::string name{ "KwReturn" };
	std::string dump{ DumpTokensToString(source, id, { token }) };

	CHECK_CONTAINS(dump, name);
}

TEST(lexer, dump_kw_last_status_name)
{
	SourceMap source{};
	FileId id{ source.Add("test.crimp", "") };

	Token token{ .type = TokenKind::KwLastStatus, .span = { id, 0, 0 } };

	std::string name{ "KwLastStatus" };
	std::string dump{ DumpTokensToString(source, id, { token }) };

	CHECK_CONTAINS(dump, name);
}

TEST(lexer, dump_kw_void_name)
{
	SourceMap source{};
	FileId id{ source.Add("test.crimp", "") };

	Token token{ .type = TokenKind::KwVoid, .span = { id, 0, 0 } };

	std::string name{ "KwVoid" };
	std::string dump{ DumpTokensToString(source, id, { token }) };

	CHECK_CONTAINS(dump, name);
}

TEST(lexer, dump_assign_name)
{
	SourceMap source{};
	FileId id{ source.Add("test.crimp", "") };

	Token token{ .type = TokenKind::Assign, .span = { id, 0, 0 } };

	std::string name{ "Assign" };
	std::string dump{ DumpTokensToString(source, id, { token }) };

	CHECK_CONTAINS(dump, name);
}

TEST(lexer, dump_plus_name)
{
	SourceMap source{};
	FileId id{ source.Add("test.crimp", "") };

	Token token{ .type = TokenKind::Plus, .span = { id, 0, 0 } };

	std::string name{ "Plus" };
	std::string dump{ DumpTokensToString(source, id, { token }) };

	CHECK_CONTAINS(dump, name);
}

TEST(lexer, dump_minus_name)
{
	SourceMap source{};
	FileId id{ source.Add("test.crimp", "") };

	Token token{ .type = TokenKind::Minus, .span = { id, 0, 0 } };

	std::string name{ "Minus" };
	std::string dump{ DumpTokensToString(source, id, { token }) };

	CHECK_CONTAINS(dump, name);
}

TEST(lexer, dump_star_name)
{
	SourceMap source{};
	FileId id{ source.Add("test.crimp", "") };

	Token token{ .type = TokenKind::Star, .span = { id, 0, 0 } };

	std::string name{ "Star" };
	std::string dump{ DumpTokensToString(source, id, { token }) };

	CHECK_CONTAINS(dump, name);
}

TEST(lexer, dump_slash_name)
{
	SourceMap source{};
	FileId id{ source.Add("test.crimp", "") };

	Token token{ .type = TokenKind::Slash, .span = { id, 0, 0 } };

	std::string name{ "Slash" };
	std::string dump{ DumpTokensToString(source, id, { token }) };

	CHECK_CONTAINS(dump, name);
}

TEST(lexer, dump_semicolon_name)
{
	SourceMap source{};
	FileId id{ source.Add("test.crimp", "") };

	Token token{ .type = TokenKind::Semicolon, .span = { id, 0, 0 } };

	std::string name{ "Semicolon" };
	std::string dump{ DumpTokensToString(source, id, { token }) };

	CHECK_CONTAINS(dump, name);
}

TEST(lexer, dump_left_paren_name)
{
	SourceMap source{};
	FileId id{ source.Add("test.crimp", "") };

	Token token{ .type = TokenKind::LParen, .span = { id, 0, 0 } };

	std::string name{ "LParen" };
	std::string dump{ DumpTokensToString(source, id, { token }) };

	CHECK_CONTAINS(dump, name);
}

TEST(lexer, dump_right_paren_name)
{
	SourceMap source{};
	FileId id{ source.Add("test.crimp", "") };

	Token token{ .type = TokenKind::RParen, .span = { id, 0, 0 } };

	std::string name{ "RParen" };
	std::string dump{ DumpTokensToString(source, id, { token }) };

	CHECK_CONTAINS(dump, name);
}

TEST(lexer, dump_left_brace_name)
{
	SourceMap source{};
	FileId id{ source.Add("test.crimp", "") };

	Token token{ .type = TokenKind::LBrace, .span = { id, 0, 0 } };

	std::string name{ "LBrace" };
	std::string dump{ DumpTokensToString(source, id, { token }) };

	CHECK_CONTAINS(dump, name);
}

TEST(lexer, dump_right_brace_name)
{
	SourceMap source{};
	FileId id{ source.Add("test.crimp", "") };

	Token token{ .type = TokenKind::RBrace, .span = { id, 0, 0 } };

	std::string name{ "RBrace" };
	std::string dump{ DumpTokensToString(source, id, { token }) };

	CHECK_CONTAINS(dump, name);
}

TEST(lexer, dump_comma_name)
{
	SourceMap source{};
	FileId id{ source.Add("test.crimp", "") };

	Token token{ .type = TokenKind::Comma, .span = { id, 0, 0 } };

	std::string name{ "Comma" };
	std::string dump{ DumpTokensToString(source, id, { token }) };

	CHECK_CONTAINS(dump, name);
}

TEST(lexer, dump_positions_one_based)
{
	std::string source{ "int\n" };

	Pipeline pipeline{ source };

	std::string expect{ "1:1 Identifier \"int\"\n2:1 Eof \"\"\n" };
	std::string dump{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(expect, dump);
}