#pragma once

#include "source_map.h"
#include "../common/span.h"

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

enum class Severity : std::uint8_t
{
	Error,
	Warning,
	Note
};

struct Note
{
	Span span;
	std::string message;
};

struct Diagnostic
{
	Severity severity;
	Span span;
	std::string message;
	std::vector<Note> notes;
};

class Diagnostics
{
public:
	explicit Diagnostics(std::size_t maxErrors = 20);

	void Emit(Diagnostic d);
	
	void Error(Span s, std::string msg);

	void Warning(Span s, std::string msg);

	bool HasErrors() const;

	std::size_t ErrorCount() const;

	bool LimitReached() const;

	const std::vector<Diagnostic>& All() const;

private:
	std::vector<Diagnostic> _list;
	std::size_t _errors{ 0 };
	std::size_t _maxErrors;
};

std::string Render(const SourceMap& source, const Diagnostic& d);

std::string RenderAllDiagnostics(const SourceMap& source, const Diagnostics& diag, std::size_t index = 0);