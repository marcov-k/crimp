#pragma once

#include "ast/ast.h"
#include "common/arena.h"
#include "diagnostics/diagnostics.h"
#include "diagnostics/source_map.h"
#include "lexer/tokens.h"

#include <optional>
#include <string>
#include <string_view>
#include <vector>

struct ActualResult
{
	std::string text{};
	bool ran{ false };
};

class Pipeline
{
public:
	Pipeline(std::string_view sourceText, std::string_view displayName = "test.crimp");

	Pipeline(const Pipeline&) = delete;
	Pipeline& operator=(const Pipeline&) = delete;
	Pipeline(Pipeline&&) = delete;
	Pipeline& operator=(Pipeline&&) = delete;

	const std::vector<Token>& Tokens();
	const AstProgram* Program();
	const AstProgram* Check();
	bool CanCheck();
	bool CheckSucceeded() const;
	std::string_view IL();
	bool CanEmit();

	// Corresponding generator method must be called first

	ActualResult GetTokenDump();
	ActualResult GetAstDump(bool typed = false);
	ActualResult GetSymbolDump();
	std::string GetRenderedDiagnostics() const;
	std::vector<std::string> GetAllDiagnostics() const;
	ActualResult GetIL();

	std::size_t GetErrorCount() const;
	std::size_t GetDiagnosticCount() const;
	const Diagnostics& GetDiagnostics() const;

private: // required destructor order
	Arena _arena{};
	SourceMap _source{};
	Diagnostics _diag{};
	FileId _fileId{};

	std::optional<std::vector<Token>> _tokens{};
	AstProgram* _program{ nullptr };
	bool _checked{ false };
	bool _checkSucceeded{ false };
	std::optional<std::string> _il{};
};