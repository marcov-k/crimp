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

#include <string>
#include <string_view>
#include <vector>

Pipeline::Pipeline(const std::string& sourceText, const std::string& displayName)
{
	_fileId = _source.Add(displayName, sourceText);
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
	if (!_program.has_value())
	{
		Tokens();
		_program.emplace(Parse(_fileId, *_tokens, _diag, _arena));
	}

	return *_program;
}

const AstProgram* Pipeline::Check()
{
	if (!_checked)
	{
		Program();
		if (_diag.HasErrors()) return nullptr;
		Analyze(*_program, _source, _diag, _arena);
		_checked = true;
	}

	return *_program;
}

bool Pipeline::CanCheck() const
{
	return !_diag.HasErrors();
}

std::string_view Pipeline::IL()
{
	if (!_il.has_value())
	{
		Check();
		if (_diag.HasErrors()) return {};
		_il.emplace(EmitIL(_source, *_program));
	}

	return *_il;
}

bool Pipeline::CanEmit() const
{
	return !_diag.HasErrors();
}

std::string Pipeline::GetTokenDump() const
{
	return DumpTokensToString(_source, _fileId, *_tokens);
}

std::string Pipeline::GetAstDump(bool typed) const
{
	return DumpAstToString(_source, *_program, typed);
}

std::string Pipeline::GetSymbolDump() const
{
	return DumpSymbolsToString(*_program);
}

std::string Pipeline::GetAllDiagnostics() const
{
	return RenderAllDiagnostics(_source, _diag);
}

std::string Pipeline::GetIL() const
{
	return *_il;
}

std::size_t Pipeline::GetErrorCount() const
{
	std::size_t errors{ 0 };
	for (const Diagnostic& d : _diag.All())
	{
		if (d.severity == Severity::Error) ++errors;
	}
	return errors;
}

std::size_t Pipeline::GetDiagnosticCount() const
{
	return _diag.All().size();
}

const Diagnostics& Pipeline::GetDiagnostics() const
{
	return _diag;
}