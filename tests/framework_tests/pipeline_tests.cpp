#include "../framework/test.h"

#include "../support/pipeline.h"

#include "ast/ast.h"
#include "diagnostics/diagnostics.h"
#include "diagnostics/source_map.h"
#include "lexer/tokens.h"

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <string>
#include <type_traits>
#include <vector>

namespace
{
	constexpr const char EMPTY_MAIN[]{ "int main()\n{\n\treturn 0;\n}\n" };
}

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
	std::string source{ EMPTY_MAIN };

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
	std::string source{ EMPTY_MAIN };

	Pipeline pipeline1{ source };
	Pipeline pipeline2{ source };

	pipeline1.Tokens();
	pipeline2.Tokens();
	pipeline1.Program();
	pipeline2.Program();
	pipeline1.Check();
	pipeline2.Check();

	std::string_view il1{ pipeline1.IL() };
	std::string_view il2{ pipeline2.IL() };

	CHECK_TEXT_EQ(pipeline1.GetTokenDump().text, pipeline2.GetTokenDump().text);
	CHECK_TEXT_EQ(pipeline1.GetAstDump().text, pipeline2.GetAstDump().text);
	CHECK_TEXT_EQ(pipeline1.GetSymbolDump().text, pipeline2.GetSymbolDump().text);
	CHECK_TEXT_EQ(il1, il2);
}

static_assert(!std::is_copy_assignable_v<Pipeline>);
static_assert(!std::is_copy_constructible_v<Pipeline>);
static_assert(!std::is_move_assignable_v<Pipeline>);
static_assert(!std::is_move_constructible_v<Pipeline>);

// Stage laziness and caching

TEST(pipeline, program_without_earlier_calls)
{
	std::string source{ EMPTY_MAIN };

	Pipeline pipeline{ source };

	const AstProgram* program{ pipeline.Program() };

	CHECK(program->body.count > 0);
}

TEST(pipeline, check_without_earlier_calls)
{
	std::string source{ EMPTY_MAIN };

	Pipeline pipeline{ source };

	const AstProgram* program{ pipeline.Check() };

	CHECK(program->body.count > 0);
}

TEST(pipeline, il_without_earlier_calls)
{
	std::string source{ EMPTY_MAIN };

	Pipeline pipeline{ source };

	std::string_view il{ pipeline.IL() };

	CHECK(!il.empty());
}

TEST(pipeline, token_dump_before_stage_requested)
{
	std::string source{ EMPTY_MAIN };

	Pipeline referencePipeline{ source };
	Pipeline checkPipeline{ source };

	referencePipeline.Tokens();

	std::string referenceDump{ referencePipeline.GetTokenDump().text };
	std::string checkDump{ checkPipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(referenceDump, checkDump);
}

TEST(pipeline, ast_dump_before_stage_requested)
{
	std::string source{ EMPTY_MAIN };

	Pipeline referencePipeline{ source };
	Pipeline checkPipeline{ source };

	referencePipeline.Tokens();
	referencePipeline.Program();

	std::string referenceDump{ referencePipeline.GetAstDump().text };
	std::string checkDump{ checkPipeline.GetAstDump().text };

	CHECK_TEXT_EQ(referenceDump, checkDump);
}

TEST(pipeline, symbol_dump_before_stage_requested)
{
	std::string source{ EMPTY_MAIN };

	Pipeline referencePipeline{ source };
	Pipeline checkPipeline{ source };

	referencePipeline.Tokens();
	referencePipeline.Program();
	referencePipeline.Check();

	std::string referenceDump{ referencePipeline.GetSymbolDump().text };
	std::string checkDump{ checkPipeline.GetSymbolDump().text };

	CHECK_TEXT_EQ(referenceDump, checkDump);
}

TEST(pipeline, get_il_before_stage_requested)
{
	std::string source{ EMPTY_MAIN };

	Pipeline referencePipeline{ source };
	Pipeline checkPipeline{ source };

	referencePipeline.Tokens();
	referencePipeline.Program();
	referencePipeline.Check();
	referencePipeline.IL();

	std::string referenceIl{ referencePipeline.GetIL().text };
	std::string checkIl{ checkPipeline.GetIL().text };

	CHECK_TEXT_EQ(referenceIl, checkIl);
}

TEST(pipeline, tokens_twice_same_address)
{
	std::string source{ EMPTY_MAIN };

	Pipeline pipeline{ source };

	std::uintptr_t tokensPtr1{ reinterpret_cast<std::uintptr_t>(&pipeline.Tokens()) };
	std::uintptr_t tokensPtr2{ reinterpret_cast<std::uintptr_t>(&pipeline.Tokens()) };

	CHECK_EQ(tokensPtr1, tokensPtr2);
}

TEST(pipeline, program_twice_same_pointer)
{
	std::string source{ EMPTY_MAIN };

	Pipeline pipeline{ source };

	pipeline.Tokens();

	std::uintptr_t programPtr1{ reinterpret_cast<std::uintptr_t>(pipeline.Program()) };
	std::uintptr_t programPtr2{ reinterpret_cast<std::uintptr_t>(pipeline.Program()) };

	CHECK_EQ(programPtr1, programPtr2);
}

TEST(pipeline, checker_twice_same_diagnostic_count)
{
	constexpr std::size_t expectedDiagnostics{ 1 };

	std::string source{ "int add(int a, int b)\n{\n\treturn a + b;\n}\n" }; // no function 'main' -> 1 checker error

	Pipeline pipeline{ source };

	pipeline.Tokens();
	pipeline.Program();
	
	pipeline.Check();

	CHECK_EQ(pipeline.GetDiagnosticCount(), expectedDiagnostics);

	pipeline.Check();

	CHECK_EQ(pipeline.GetDiagnosticCount(), expectedDiagnostics);
}

TEST(pipeline, il_twice_data_pointer)
{
	std::string source{ EMPTY_MAIN };

	Pipeline pipeline{ source };

	pipeline.Tokens();
	pipeline.Program();
	pipeline.Check();

	std::uintptr_t ilPtr1{ reinterpret_cast<std::uintptr_t>(pipeline.IL().data()) };
	std::uintptr_t ilPtr2{ reinterpret_cast<std::uintptr_t>(pipeline.IL().data()) };

	CHECK_EQ(ilPtr1, ilPtr2);
}

TEST(pipeline, token_dump_twice_same_string)
{
	std::string source{ EMPTY_MAIN };

	Pipeline pipeline{ source };

	pipeline.Tokens();

	std::string dump1{ pipeline.GetTokenDump().text };
	std::string dump2{ pipeline.GetTokenDump().text };

	CHECK_TEXT_EQ(dump1, dump2);
}

// Stopping rules

TEST(pipeline, lexer_error)
{
	std::string source{ "@" };

	Pipeline pipeline{ source };

	pipeline.Tokens();
	std::size_t lexerDiagCount{ pipeline.GetDiagnosticCount() };

	pipeline.Program();

	CHECK(!pipeline.CanCheck());
	pipeline.Check();
	std::size_t checkerDiagCount{ pipeline.GetDiagnosticCount() };

	CHECK(!pipeline.CanEmit());
	pipeline.IL();
	
	CHECK_EQ(lexerDiagCount, checkerDiagCount);
}

TEST(pipeline, parser_error)
{
	std::string source{ "int main()\n{\n\treturn 0\n}\n" };

	Pipeline pipeline{ source };

	pipeline.Tokens();
	pipeline.Program();
	std::size_t parserDiagCount{ pipeline.GetDiagnosticCount() };

	CHECK(!pipeline.CanCheck());
	pipeline.Check();
	std::size_t checkerDiagCount{ pipeline.GetDiagnosticCount() };

	CHECK(!pipeline.CanEmit());
	pipeline.IL();

	CHECK_EQ(parserDiagCount, checkerDiagCount);
}

TEST(pipeline, checker_error)
{
	std::string source{ "int main()\n{\n\treturn i;\n}\n" };

	Pipeline pipeline{ source };

	pipeline.Tokens();
	const AstProgram* program{ pipeline.Program() };
	CHECK(program != nullptr);

	CHECK(pipeline.CanCheck());
	pipeline.Check();

	CHECK(!pipeline.CanEmit());
	std::string_view il{ pipeline.IL() };
	CHECK(il.empty());
}

TEST(pipeline, lexer_error_in_valid_program)
{
	std::string source{ "int main()\n{\n\t@;\n\treturn 0;\n}\n" };

	Pipeline pipeline{ source };

	pipeline.Tokens();
	std::size_t lexerDiagCount{ pipeline.GetDiagnosticCount() };
	CHECK(lexerDiagCount > 0);

	const AstProgram* program{ pipeline.Program() };
	CHECK(program != nullptr);

	CHECK(!pipeline.CanCheck());
	pipeline.Check();
	std::size_t checkerDiagCount{ pipeline.GetDiagnosticCount() };

	CHECK_EQ(lexerDiagCount, checkerDiagCount);

	CHECK(!pipeline.CanEmit());
	std::string_view il{ pipeline.IL() };
	CHECK(il.empty());
}

TEST(pipeline, can_check_before_stages_run_false)
{
	std::string source{ "@" };

	Pipeline pipeline{ source };

	CHECK(!pipeline.CanCheck());
}

TEST(pipeline, can_check_before_stages_run_true)
{
	std::string source{ EMPTY_MAIN };

	Pipeline pipeline{ source };

	CHECK(pipeline.CanCheck());
}

TEST(pipeline, can_emit_before_stages_run)
{
	std::string source{ "@" };

	Pipeline pipeline{ source };

	CHECK(!pipeline.CanEmit());
}

TEST(pipeline, get_il_when_refused)
{
	std::string source{ "@" };

	Pipeline pipeline{ source };

	CHECK(!pipeline.CanEmit());
	std::string_view il{ pipeline.IL() };
	CHECK(il.empty());
}

TEST(pipeline, refused_check_called_twice)
{
	std::string source{ "@" };

	Pipeline pipeline{ source };

	pipeline.Check();
	std::size_t diagCount1{ pipeline.GetDiagnosticCount() };

	pipeline.Check();
	std::size_t diagCount2{ pipeline.GetDiagnosticCount() };

	CHECK_EQ(diagCount1, diagCount2);
}

TEST(pipeline, refused_emit_called_twice)
{
	std::string source{ "@" };

	Pipeline pipeline{ source };

	pipeline.IL();
	std::size_t diagCount1{ pipeline.GetDiagnosticCount() };

	pipeline.IL();
	std::size_t diagCount2{ pipeline.GetDiagnosticCount() };

	CHECK_EQ(diagCount1, diagCount2);
}

TEST(pipeline, symbol_dump_with_parser_error)
{
	std::string source{ "int main()\n{\n\treturn 0\n}\n" };

	Pipeline pipeline{ source };

	pipeline.Tokens();
	pipeline.Program();
	pipeline.Check();
	ActualResult dump{ pipeline.GetSymbolDump() };

	CHECK(!dump.ran);
}