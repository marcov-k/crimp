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

class Pipeline
{
public:
	Pipeline(const std::string& sourceText, const std::string& displayName = "test.crimp");

	Pipeline(const Pipeline&) = delete;
	Pipeline& operator=(const Pipeline&) = delete;
	Pipeline(Pipeline&&) = delete;
	Pipeline& operator=(Pipeline&&) = delete;

	const std::vector<Token>& Tokens();
	const AstProgram* Program();
	const AstProgram* Check();
	bool CanCheck() const;
	const std::string& IL();
	bool CanEmit() const;

	// Corresponding generator method must be called first

	std::string GetTokenDump() const;
	std::string GetAstDump(bool typed = false) const;
	std::string GetSymbolDump() const;
	std::string GetAllDiagnostics() const;
	std::string GetIL() const;

	std::size_t GetErrorCount() const;
	std::size_t GetDiagnosticCount() const;
	const Diagnostics& GetDiagnostics() const;

private:
	Arena _arena{};
	SourceMap _source;
	Diagnostics _diag{};
	FileId _fileId{};

	std::optional<std::vector<Token>> _tokens{};
	std::optional<AstProgram*> _program{};
	bool _checked{ false };
	std::optional<std::string> _il{};
};