#include "../framework/test.h"

#include "../support/file_utils.h"
#include "../support/golden_paths.h"
#include "../support/pipeline.h"

#include "ast/ast.h"
#include "parser/parser.h"

#include <cassert>
#include <cstddef>
#include <filesystem>
#include <format>
#include <queue>
#include <string>

namespace
{
	const std::filesystem::path GOLDEN_PATH{ GetGoldenDirectory() / "unit" / "parser" };
}

// Valid programs

TEST(parser, empty_source)
{
	std::string source{};

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{};
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, comment_only)
{
	std::string source{ "// comment" };

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{};
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, whitespace_only)
{
	std::string source{ "  \t \n\t  " };

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{};
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, empty_main)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "empty_main.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "empty_main.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, param_list_none)
{
	std::string source{ "void Func() {}" };

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "param_list_none.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, param_list_one)
{
	std::string source{ "void Func(int p) {}" };

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	bool existed;
	std::string expect{ ReadFileString(GOLDEN_PATH / "param_list_one.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, param_list_twenty)
{
	constexpr std::size_t params{ 20 };

	std::string param{ "int p" };
	std::string source{ "void Func(" };
	for (std::size_t i{ 1 }; i <= params; ++i)
	{
		source.append(std::format("{}{}", param, i));
		if (i + 1 <= params) source.append(", ");
	}
	source.append(") {}");

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ "(function void Func (" };
	for (std::size_t i{ 1 }; i <= params; ++i)
	{
		expect.append(std::format("(param {}{})", param, i));
		if (i + 1 <= params) expect.push_back(' ');
	}
	expect.append(")\n  (block))\n");
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, return_value)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "return_value.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "return_value.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, return_name)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "return_name.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "return_name.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, return_paren)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "return_paren.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "return_paren.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, return_expr)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "return_expr.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "return_expr.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, return_none)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "return_none.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "return_none.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, var_decl_literal)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "var_decl_literal.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "var_decl_literal.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, var_decl_name)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "var_decl_name.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "var_decl_name.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, var_decl_call)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "var_decl_call.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "var_decl_call.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, var_decl_binary)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "var_decl_binary.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();
	
	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "var_decl_binary.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, var_decl_string)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "var_decl_string.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "var_decl_string.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, var_decl_paren)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "var_decl_paren.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "var_decl_paren.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, call_no_args)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "call_no_args.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "call_no_args.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, call_three_args)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "call_three_args.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "call_three_args.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, call_nested)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "call_nested.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };
	
	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "call_nested.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, call_expr)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "call_expr.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "call_expr.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, three_functions)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "three_functions.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "three_functions.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, empty_block)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "empty_block.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "empty_block.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, one_thousand_stmts_in_block)
{
	constexpr std::size_t stmts{ 1000 };

	std::string source{ "void Func()\n{\n" };
	for (std::size_t i{ 1 }; i <= stmts; ++i)
	{
		source.append(std::format("\tint s{} = {};\n", i, i));
	}
	source.push_back('}');

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ "(function void Func ()\n  (block\n" };
	for (std::size_t i{ 1 }; i <= stmts; ++i)
	{
		expect.append(std::format("    (var int s{} (int {}))", i, i));
		if (i + 1 <= stmts) expect.push_back('\n');
	}
	expect.append("))\n");
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, a_b_declaration)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "a_b_declaration.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "a_b_declaration.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, a_b_call_stmt)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "a_b_call_stmt.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "a_b_call_stmt.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, a_expression_stmt)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "a_expression_stmt.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "a_expression_stmt.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, type_named_like_kw_prefix)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "type_named_like_kw_prefix.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "type_named_like_kw_prefix.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, comments_between_tokens)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "comments_between_tokens.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "comments_between_tokens.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

// Operators and precedence

TEST(parser, double_plus)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "double_plus.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "double_plus.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, double_minus)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "double_minus.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "double_minus.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, double_plus_grouped)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "double_plus_grouped.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "double_plus_grouped.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, double_minus_grouped)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "double_minus_grouped.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "double_minus_grouped.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, minus_plus)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "minus_plus.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "minus_plus.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, plus_minus)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "plus_minus.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "plus_minus.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, name_in_paren)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "name_in_paren.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "name_in_paren.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, literal_in_paren)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "literal_in_paren.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "literal_in_paren.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, exprs_as_args)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "exprs_as_args.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "exprs_as_args.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, plus_times)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "plus_times.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "plus_times.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, times_plus)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "times_plus.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "times_plus.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, minus_divide)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "minus_divide.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };
	
	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "minus_divide.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, double_divide)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "double_divide.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "double_divide.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, unary_minus_single)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "unary_minus_single.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "unary_minus_single.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, unary_minus_double)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "unary_minus_double.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "unary_minus_double.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, minus_negative)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "minus_negative.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();
	
	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "minus_negative.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, negative_plus)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "negative_plus.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "negative_plus.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, negative_times)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "negative_times.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();
	
	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "negative_times.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, negative_plus_grouped)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "negative_plus_grouped.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "negative_plus_grouped.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, negative_call)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "negative_call.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "negative_call.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

TEST(parser, minus_negative_literal)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "minus_negative_literal.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);

	std::string expect{ ReadFileString(GOLDEN_PATH / "minus_negative_literal.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

// Errors

// expressions

TEST(parser, return_half_expr)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "return_half_expr.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "return_half_expr.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "return_half_expr.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, return_missing_close_paren)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "return_missing_close_paren.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "return_missing_close_paren.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "return_missing_close_paren.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, return_close_paren)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "return_close_paren.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 2);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "return_close_paren.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "return_close_paren.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, call_missing_close_paren)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "call_missing_close_paren.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "call_missing_close_paren.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "call_missing_close_paren.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, call_missing_second_arg)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "call_missing_second_arg.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "call_missing_second_arg.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "call_missing_second_arg.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, call_missing_first_arg)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "call_missing_first_arg.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "call_missing_first_arg.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "call_missing_first_arg.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, call_missing_comma)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "call_missing_comma.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 3);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "call_missing_comma.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "call_missing_comma.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, var_decl_empty)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "var_decl_empty.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "var_decl_empty.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "var_decl_empty.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, plus_unknown_char)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "plus_unknown_char.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Tokens();
	std::size_t lexerDiags{ pipeline.GetDiagnosticCount() };

	pipeline.Program();
	std::size_t parserDiags{ pipeline.GetDiagnosticCount() };

	CHECK_EQ(parserDiags, lexerDiags);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "plus_unknown_char.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "plus_unknown_char.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

// statements

TEST(parser, return_literal_brace)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "return_literal_brace.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "return_literal_brace.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "return_literal_brace.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, return_expr_brace)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "return_expr_brace.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "return_expr_brace.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "return_expr_brace.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, var_decl_no_assign_empty)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "var_decl_no_assign_empty.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "var_decl_no_assign_empty.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "var_decl_no_assign_empty.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, var_decl_no_name)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "var_decl_no_name.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "var_decl_no_name.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "var_decl_no_name.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, var_decl_no_assign)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "var_decl_no_assign.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "var_decl_no_assign.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "var_decl_no_assign.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, three_name_stmt)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "three_name_stmt.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "three_name_stmt.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "three_name_stmt.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, three_missing_semicolons)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "three_missing_semicolons.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 3);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "three_missing_semicolons.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "three_missing_semicolons.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, valid_after_missing_semicolon)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "valid_after_missing_semicolon.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "valid_after_missing_semicolon.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "valid_after_missing_semicolon.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

// blocks and functions

TEST(parser, open_brace_at_end_of_file)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "open_brace_at_end_of_file.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "open_brace_at_end_of_file.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "open_brace_at_end_of_file.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, open_brace_before_func)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "open_brace_before_func.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 3);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "open_brace_before_func.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "open_brace_before_func.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, func_decl_missing_comma)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "func_decl_missing_comma.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "func_decl_missing_comma.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "func_decl_missing_comma.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, func_decl_missing_second_param)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "func_decl_missing_second_param.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "func_decl_missing_second_param.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "func_decl_missing_second_param.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, func_decl_missing_param_name)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "func_decl_missing_param_name.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "func_decl_missing_param_name.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "func_decl_missing_param_name.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, func_decl_comma_only)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "func_decl_comma_only.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 2);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "func_decl_comma_only.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "func_decl_comma_only.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, func_decl_semicolon)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "func_decl_semicolon.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "func_decl_semicolon.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "func_decl_semicolon.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, func_decl_no_body)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "func_decl_no_body.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "func_decl_no_body.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "func_decl_no_body.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, func_decl_no_paren)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "func_decl_no_paren.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "func_decl_no_paren.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "func_decl_no_paren.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, func_decl_no_name)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "func_decl_no_name.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "func_decl_no_name.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "func_decl_no_name.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, func_decl_no_close_paren)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "func_decl_no_close_paren.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "func_decl_no_close_paren.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "func_decl_no_close_paren.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

// top level

TEST(parser, stray_semicolon)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "stray_semicolon.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "stray_semicolon.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "stray_semicolon.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, stray_brace)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "stray_brace.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "stray_brace.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "stray_brace.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, stray_paren)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "stray_paren.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "stray_paren.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "stray_paren.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, stray_integer)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "stray_integer.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "stray_integer.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "stray_integer.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, stray_string)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "stray_string.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "stray_string.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "stray_string.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, stray_return)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "stray_return.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "stray_return.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "stray_return.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, stray_assign)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "stray_assign.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "stray_assign.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "stray_assign.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, stray_brace_between_funcs)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "stray_brace_between_funcs.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "stray_brace_between_funcs.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "stray_brace_between_funcs.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, stray_paren_in_block)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "stray_paren_in_block.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "stray_paren_in_block.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "stray_paren_in_block.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, double_close_brace)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "double_close_brace.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "double_close_brace.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "double_close_brace.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, errors_in_two_funcs)
{
	bool existed;
	std::string source{ ReadFileString(GOLDEN_PATH / "errors_in_two_funcs.crimp", existed) };
	assert(existed);

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 2);

	std::string expectDiag{ ReadFileString(GOLDEN_PATH / "errors_in_two_funcs.diag", existed) };
	assert(existed);
	std::string renderDiag{ pipeline.GetRenderedDiagnostics() };

	CHECK_TEXT_EQ(expectDiag, renderDiag);

	std::string expectDump{ ReadFileString(GOLDEN_PATH / "errors_in_two_funcs.ast", existed) };
	assert(existed);
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expectDump, dump);
}

TEST(parser, one_hundred_errors_before_func)
{
	constexpr std::size_t errors{ 100 };

	std::string source{};
	for (std::size_t i{ 0 }; i < errors; ++i)
	{
		source.append(";\n");
	}
	source.append("void Func() {}");

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string expect{ "(function void Func ()\n  (block))\n" };
	std::string dump{ pipeline.GetAstDump().text };

	CHECK_TEXT_EQ(expect, dump);
}

// limits and robustness

TEST(parser, one_hundred_independent_errors)
{
	constexpr std::size_t errors{ 100 };
	constexpr std::size_t errorCap{ 20 };

	std::string source{ "void Func()\n{\n" };
	for (std::size_t i{ 0 }; i < errors; ++i)
	{
		source.append("\tint x = 1;\n\tint y = 2\n");
	}
	source.push_back('}');

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), errorCap);
}

TEST(parser, ten_thousand_open_parens)
{
	constexpr std::size_t parens{ 10'000 };

	std::string source{ "void Func()\n{\n\t" };
	for (std::size_t i{ 0 }; i < parens; ++i)
	{
		source.push_back('(');
	}
	source.push_back('5');
	for (std::size_t i{ 0 }; i < parens; ++i)
	{
		source.push_back(')');
	}
	source.append(";\n}");

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string snippet{ "expression nested too deeply" };
	std::string diag{ pipeline.GetRenderedDiagnostics() };

	CHECK_CONTAINS(diag, snippet);
}

TEST(parser, expr_one_below_max_depth)
{
	constexpr std::size_t depth{ 300 - 1 };

	std::string source{ "void Func()\n{\n\t" };
	for (std::size_t i{ 0 }; i < depth; ++i)
	{
		source.push_back('(');
	}
	source.push_back('5');
	for (std::size_t i{ 0 }; i < depth; ++i)
	{
		source.push_back(')');
	}
	source.append(";\n}");

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
}

TEST(parser, expr_at_max_depth)
{
	constexpr std::size_t depth{ 300 };

	std::string source{ "void Func()\n{\n\t" };
	for (std::size_t i{ 0 }; i < depth; ++i)
	{
		source.push_back('(');
	}
	source.push_back('5');
	for (std::size_t i{ 0 }; i < depth; ++i)
	{
		source.push_back(')');
	}
	source.append(";\n}");

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string snippet{ "expression nested too deeply" };
	std::string diag{ pipeline.GetRenderedDiagnostics() };

	CHECK_CONTAINS(diag, snippet);
}

TEST(parser, expr_one_above_max_depth)
{
	constexpr std::size_t depth{ 300 + 1 };

	std::string source{ "void Func()\n{\n\t" };
	for (std::size_t i{ 0 }; i < depth; ++i)
	{
		source.push_back('(');
	}
	source.push_back('5');
	for (std::size_t i{ 0 }; i < depth; ++i)
	{
		source.push_back(')');
	}
	source.append(";\n}");

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 1);

	std::string snippet{ "expression nested too deeply" };
	std::string diag{ pipeline.GetRenderedDiagnostics() };

	CHECK_CONTAINS(diag, snippet);
}

TEST(parser, fifty_thousand_term_chain)
{
	constexpr std::size_t terms{ 50'000 };

	std::string source{ "void Func()\n{\n\t" };
	for (std::size_t i{ 0 }; i < terms; ++i)
	{
		source.push_back('1');
		if (i + 1 < terms) source.append(" + ");
	}
	source.append(";\n}");

	Pipeline pipeline{ source };

	pipeline.Program();

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
}

TEST(parser, empty_source_gives_empty_program)
{
	std::string source{};

	Pipeline pipeline{ source };

	const AstProgram* program{ pipeline.Program() };

	CHECK_EQ(pipeline.GetDiagnosticCount(), 0);
	CHECK_EQ(program->body.count, 0);
}