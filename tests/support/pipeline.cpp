#include "pipeline.h"

#include "ast/ast.h"
#include "ast/ast_dump.h"
#include "checker/checker.h"
#include "checker/symbols_dump.h"
#include "emitter/emitter.h"
#include "lexer/lexer.h"
#include "lexer/tokens.h"
#include "lexer/tokens_dump.h"
#include "parser/parser.h"

#include <cassert>
#include <string>
#include <string_view>
#include <vector>

Pipeline::Pipeline(std::string_view sourceText, std::string_view displayName)
{
	_fileId = _source.Add(std::string{ displayName }, std::string{ sourceText });
}

const std::vector<Token>& Pipeline::Tokens()
{
	if (!_tokens.has_value())
	{
		_tokens.emplace(Lex(_source, _fileId, _diag));
	}

	return *_tokens;
}

const AstProgram* Pipeline::Program()
{
	if (!_program)
	{
		Tokens();
		_program = Parse(_fileId, *_tokens, _diag, _arena);
	}

	return _program;
}

const AstProgram* Pipeline::Check()
{
	if (!_checked)
	{
		Program();
		if (_diag.HasErrors()) return nullptr;
		Analyze(_program, _source, _diag, _arena);
		if (!_diag.HasErrors()) _checkSucceeded = true;
		_checked = true;
	}

	return _program;
}

bool Pipeline::CanCheck()
{
	Program();
	return !_diag.HasErrors();
}

bool Pipeline::CheckSucceeded() const
{
	return _checkSucceeded;
}

std::string_view Pipeline::IL()
{
	if (!_il.has_value())
	{
		Check();
		if (_diag.HasErrors()) return {};
		_il.emplace(EmitIL(_source, _program));
	}

	return *_il;
}

bool Pipeline::CanEmit()
{
	Check();
	return !_diag.HasErrors();
}

ActualResult Pipeline::GetTokenDump()
{
	Tokens();
	return { DumpTokensToString(_source, _fileId, *_tokens), true };
}

ActualResult Pipeline::GetAstDump(bool typed)
{
	Program();
	return { DumpAstToString(_source, _program, typed), true };
}

ActualResult Pipeline::GetSymbolDump()
{
	Check();
	if (!CheckSucceeded()) return { "", false };
	return { DumpSymbolsToString(_program), true };
}

std::string Pipeline::GetRenderedDiagnostics() const
{
	return RenderAllDiagnostics(_source, _diag);
}

std::vector<std::string> Pipeline::GetAllDiagnostics() const
{
	std::vector<std::string> diags{};
	diags.reserve(_diag.All().size());
	for (const Diagnostic& d : _diag.All())
	{
		diags.push_back(Render(_source, d));
	}
	return diags;
}

ActualResult Pipeline::GetIL()
{
	if (!CanEmit()) return { "", false };
	IL();
	return { *_il, true };
}

std::size_t Pipeline::GetErrorCount() const
{
	return _diag.ErrorCount();
}

std::size_t Pipeline::GetDiagnosticCount() const
{
	return _diag.All().size();
}

const Diagnostics& Pipeline::GetDiagnostics() const
{
	return _diag;
}