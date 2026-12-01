#include "../framework/test.h"

#include "../support/pipeline.h"

#include "ast/ast.h"
#include "diagnostics/diagnostics.h"
#include "diagnostics/source_map.h"
#include "lexer/tokens.h"

#include <chrono>
#include <cstddef>
#include <string>
#include <type_traits>
#include <vector>

// Construction and ownership

TEST(pipeline, empty_source)
{
	std::string source{ "" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };

	CHECK_EQ(tokens.size(), 1);
	CHECK(tokens[0].type == TokenKind::Eof);

	const AstProgram* program{ pipeline.Program() };

	CHECK_EQ(program->body.count, 0);

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
}

TEST(pipeline, default_display_name)
{
	std::string source{ "error" };

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK(pipeline.GetDiagnosticCount() > 0);

	for (const std::string& diag : pipeline.GetAllDiagnostics())
	{
		CHECK(diag.starts_with("test.crimp:"));
	}
}

TEST(pipeline, custom_display_name)
{
	std::string source{ "error" };
	std::string displayName{ "custom_display_name.crimp" };

	Pipeline pipeline{ source, displayName };

	pipeline.Program();

	CHECK(pipeline.GetDiagnosticCount() > 0);

	for (const std::string& diag : pipeline.GetAllDiagnostics())
	{
		CHECK(diag.starts_with(displayName + ":"));
	}
}

TEST(pipeline, display_name_with_path_separator)
{
	std::string source{ "error" };
	std::string displayName{ "display_name_with/separator.crimp" };

	Pipeline pipeline{ source, displayName };

	pipeline.Program();

	CHECK(pipeline.GetDiagnosticCount() > 0);

	for (const std::string& diag : pipeline.GetAllDiagnostics())
	{
		CHECK(diag.starts_with(displayName + ":"));
	}
}

TEST(pipeline, display_name_with_non_ascii)
{
	std::string source{ "error" };
	std::string displayName{ "display_name_with_é.crimp" };

	Pipeline pipeline{ source, displayName };

	pipeline.Program();

	CHECK(pipeline.GetDiagnosticCount() > 0);

	for (const std::string& diag : pipeline.GetAllDiagnostics())
	{
		CHECK(diag.starts_with(displayName + ":"));
	}
}

TEST(pipeline, large_source_1MB)
{
	constexpr auto timeLimit{ std::chrono::duration_cast<std::chrono::steady_clock::duration>(std::chrono::duration<double>{ 1.0 }) };
	constexpr const char sourceBase[]{ "int main()\n{\n" };
	constexpr const char lineBase[]{ "\tint tN = 1;\n" };
	constexpr std::size_t lines{ (std::size_t(1024) * 1024 - sizeof(sourceBase) - 2) / sizeof(lineBase) };

	std::string source{ sourceBase };
	for (std::size_t i{ 0 }; i < lines; ++i)
	{
		std::string line{ lineBase };
		line.replace(6, 1, std::to_string(i));
		source.append(line);
	}
	source.append("}\n");

	const auto startTime{ std::chrono::steady_clock::now() };

	Pipeline pipeline{ source };

	pipeline.Tokens();

	auto duration{ std::chrono::steady_clock::now() - startTime };
	CHECK(duration < timeLimit);
}

TEST(pipeline, source_containing_null_byte)
{
	std::string source("int x\0y", 7);

	Pipeline pipeline{ source };

	pipeline.Tokens();

	CHECK_EQ(pipeline.GetErrorCount(), 1);
	for (const std::string& diag : pipeline.GetAllDiagnostics())
	{
		CHECK_CONTAINS(diag, "encountered unknown character");
	}
}

TEST(pipeline, source_with_bom)
{
	std::string source{ "\xEF\xBB\xBFint" };

	Pipeline pipeline{ source };

	const std::vector<Token>& tokens{ pipeline.Tokens() };

	CHECK_EQ(tokens.size(), 2);
	CHECK_EQ(tokens[0].span.begin, 0);
}

TEST(pipeline, destroyed_after_full_run) // under ASan
{
	std::string source{ "int main()\n{\n\treturn 0;\n}\n" };

	{
		Pipeline pipeline{ source };

		pipeline.IL();
	}
}

TEST(pipeline, two_pipelines_different_sources)
{
	std::string source1{ "" };
	std::string source2{ "int" };

	Pipeline pipeline1{ source1 };
	Pipeline pipeline2{ source2 };

	const std::vector<Token>& tokens1{ pipeline1.Tokens() };
	const std::vector<Token>& tokens2{ pipeline2.Tokens() };

	const AstProgram* program1{ pipeline1.Program() };
	const AstProgram* program2{ pipeline2.Program() };

	CHECK(tokens1.size() != tokens2.size());
	CHECK(program1 != program2);
	CHECK(tokens1[0].type != tokens2[0].type);
	CHECK(pipeline1.GetDiagnosticCount() != pipeline2.GetDiagnosticCount());
}

TEST(pipeline, two_pipelines_same_source)
{
	std::string source{ "int main()\n{\n\treturn 0;\n}\n" };

	Pipeline pipeline1{ source };
	Pipeline pipeline2{ source };

	std::string_view il1{ pipeline1.IL() };
	std::string_view il2{ pipeline2.IL() };

	CHECK_TEXT_EQ(pipeline1.GetTokenDump(), pipeline2.GetTokenDump());
	CHECK_TEXT_EQ(pipeline1.GetAstDump(), pipeline2.GetAstDump());
	CHECK_TEXT_EQ(pipeline1.GetSymbolDump(), pipeline2.GetSymbolDump());
	CHECK_TEXT_EQ(il1, il2);
}

static_assert(!std::is_copy_assignable_v<Pipeline>);
static_assert(!std::is_copy_constructible_v<Pipeline>);
static_assert(!std::is_move_assignable_v<Pipeline>);
static_assert(!std::is_move_constructible_v<Pipeline>);