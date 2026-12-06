#include "../framework/test.h"

#include "common/arena.h"
#include "checker/names.h"
#include "checker/scopes.h"
#include "checker/symbols.h"
#include "checker/types.h"

#include <cstddef>
#include <cstdint>
#include <deque>
#include <string>
#include <vector>

namespace
{
	void GuardReturnEarly(Scopes& scopes, bool returnEarly)
	{
		ScopeGuard guard{ scopes };

		if (returnEarly) return;

		[[maybe_unused]] ScopeGuard* guardPtr{ &guard };
	}
}

// Basics

TEST(scopes, declare_then_lookup)
{
	Arena arena{};
	Names names{ arena };
	Scopes scopes{};
	ScopeGuard guard{ scopes };

	std::string name{ "test" };
	NameId id{ names.Intern(name) };

	Symbol* symbol{ arena.Create<Symbol>() };
	symbol->nameId = id;

	scopes.Declare(id, symbol);

	std::uintptr_t ptr1{ reinterpret_cast<std::uintptr_t>(symbol) };
	std::uintptr_t ptr2{ reinterpret_cast<std::uintptr_t>(scopes.Lookup(id)) };

	CHECK_EQ(ptr1, ptr2);
}

TEST(scopes, never_declared_lookup)
{
	Arena arena{};
	Names names{ arena };
	Scopes scopes{};
	ScopeGuard guard{ scopes };

	std::string name{ "test" };
	NameId id{ names.Intern(name) };

	CHECK(!scopes.Lookup(id));
}

TEST(scopes, lookup_with_empty_stack)
{
	Arena arena{};
	Names names{ arena };
	Scopes scopes{};

	std::string name{ "test" };
	NameId id{ names.Intern(name) };

	CHECK(!scopes.Lookup(id));
}

TEST(scopes, first_declare_returns_null)
{
	Arena arena{};
	Names names{ arena };
	Scopes scopes{};
	ScopeGuard guard{ scopes };

	std::string name{ "test" };
	NameId id{ names.Intern(name) };

	Symbol* symbol{ arena.Create<Symbol>() };
	symbol->nameId = id;

	CHECK(!scopes.Declare(id, symbol));
}

// Duplicates

TEST(scopes, second_declaration_returns_first_symbol)
{
	Arena arena{};
	Names names{ arena };
	Scopes scopes{};
	ScopeGuard guard{ scopes };

	std::string name{ "test" };
	NameId id{ names.Intern(name) };

	Symbol* symbol1{ arena.Create<Symbol>() };
	symbol1->nameId = id;
	Symbol* symbol2{ arena.Create<Symbol>() };
	symbol2->nameId = id;

	std::uintptr_t ptr1{ reinterpret_cast<std::uintptr_t>(symbol1) };

	scopes.Declare(id, symbol1);
	
	std::uintptr_t declPtr{ reinterpret_cast<std::uintptr_t>(scopes.Declare(id, symbol2)) };

	CHECK_EQ(ptr1, declPtr);

	std::uintptr_t lookupPtr{ reinterpret_cast<std::uintptr_t>(scopes.Lookup(id)) };

	CHECK_EQ(ptr1, lookupPtr);
}

TEST(scopes, same_name_in_different_scopes)
{
	Arena arena{};
	Names names{ arena };
	Scopes scopes1{};
	Scopes scopes2{};
	ScopeGuard guard1{ scopes1 };
	ScopeGuard guard2{ scopes2 };

	std::string name{ "test" };
	NameId id{ names.Intern(name) };

	Symbol* symbol{ arena.Create<Symbol>() };
	symbol->nameId = id;

	CHECK(!scopes1.Declare(id, symbol));
	CHECK(!scopes2.Declare(id, symbol));
}

// Shadowing

TEST(scopes, inner_declaration_shadows_outer)
{
	Arena arena{};
	Names names{ arena };
	Scopes scopes{};
	ScopeGuard guard1{ scopes };

	std::string name{ "test" };
	NameId id{ names.Intern(name) };

	Symbol* symbol1{ arena.Create<Symbol>() };
	symbol1->nameId = id;
	std::uintptr_t symbol1Ptr{ reinterpret_cast<std::uintptr_t>(symbol1) };

	Symbol* symbol2{ arena.Create<Symbol>() };
	symbol2->nameId = id;
	std::uintptr_t symbol2Ptr{ reinterpret_cast<std::uintptr_t>(symbol2) };

	scopes.Declare(id, symbol1);

	{
		ScopeGuard guard2{ scopes };
		CHECK(!scopes.Declare(id, symbol2));

		std::uintptr_t lookupPtrInner{ reinterpret_cast<std::uintptr_t>(scopes.Lookup(id)) };
		CHECK_EQ(symbol2Ptr, lookupPtrInner);
	}

	std::uintptr_t lookupPtr{ reinterpret_cast<std::uintptr_t>(scopes.Lookup(id)) };
	CHECK_EQ(symbol1Ptr, lookupPtr);
}

TEST(scopes, lookup_finds_name_three_levels_up)
{
	constexpr std::size_t depth{ 3 };

	Arena arena{};
	Names names{ arena };
	Scopes scopes{};
	std::deque<ScopeGuard> guards{};
	guards.emplace_back(scopes);

	std::string name{ "test" };
	NameId id{ names.Intern(name) };

	Symbol* symbol{ arena.Create<Symbol>() };
	symbol->nameId = id;
	std::uintptr_t symbolPtr{ reinterpret_cast<std::uintptr_t>(symbol) };

	scopes.Declare(id, symbol);

	for (std::size_t i{ 0 }; i < depth; ++i)
	{
		guards.emplace_back(scopes);
	}

	std::uintptr_t lookupPtr{ reinterpret_cast<std::uintptr_t>(scopes.Lookup(id)) };
	CHECK_EQ(symbolPtr, lookupPtr);
}

TEST(scopes, lookup_finds_name_five_levels_up)
{
	constexpr std::size_t depth{ 5 };

	Arena arena{};
	Names names{ arena };
	Scopes scopes{};
	std::deque<ScopeGuard> guards{};
	guards.emplace_back(scopes);

	std::string name{ "test" };
	NameId id{ names.Intern(name) };

	Symbol* symbol{ arena.Create<Symbol>() };
	symbol->nameId = id;
	std::uintptr_t symbolPtr{ reinterpret_cast<std::uintptr_t>(symbol) };

	scopes.Declare(id, symbol);

	for (std::size_t i{ 0 }; i < depth; ++i)
	{
		guards.emplace_back(scopes);
	}

	std::uintptr_t lookupPtr{ reinterpret_cast<std::uintptr_t>(scopes.Lookup(id)) };
	CHECK_EQ(symbolPtr, lookupPtr);
}

TEST(scopes, lookup_finds_name_ten_levels_up)
{
	constexpr std::size_t depth{ 10 };

	Arena arena{};
	Names names{ arena };
	Scopes scopes{};
	std::deque<ScopeGuard> guards{};
	guards.emplace_back(scopes);

	std::string name{ "test" };
	NameId id{ names.Intern(name) };

	Symbol* symbol{ arena.Create<Symbol>() };
	symbol->nameId = id;
	std::uintptr_t symbolPtr{ reinterpret_cast<std::uintptr_t>(symbol) };

	scopes.Declare(id, symbol);

	for (std::size_t i{ 0 }; i < depth; ++i)
	{
		guards.emplace_back(scopes);
	}

	std::uintptr_t lookupPtr{ reinterpret_cast<std::uintptr_t>(scopes.Lookup(id)) };
	CHECK_EQ(symbolPtr, lookupPtr);
}

TEST(scopes, shadowing_resolves_to_innermost)
{
	constexpr std::size_t depth{ 5 };

	Arena arena{};
	Names names{ arena };
	Scopes scopes{};
	std::deque<ScopeGuard> guards{};
	guards.emplace_back(scopes);

	std::string name{ "test" };
	NameId id{ names.Intern(name) };

	std::vector<std::uintptr_t> symbolPtrs{};
	symbolPtrs.reserve(depth + 1);
	Symbol* symbol{ arena.Create<Symbol>() };
	symbol->nameId = id;
	symbolPtrs.push_back(reinterpret_cast<std::uintptr_t>(symbol));
	scopes.Declare(id, symbol);

	for (std::size_t i{ 0 }; i < depth; ++i)
	{
		guards.emplace_back(scopes);
		symbol = arena.Create<Symbol>();
		symbol->nameId = id;
		symbolPtrs.push_back(reinterpret_cast<std::uintptr_t>(symbol));
		scopes.Declare(id, symbol);
	}

	for (std::size_t i{ 0 }; i < depth; ++i)
	{
		std::uintptr_t symbolPtr{ symbolPtrs.back() };
		std::uintptr_t lookupPtr{ reinterpret_cast<std::uintptr_t>(scopes.Lookup(id)) };

		CHECK_EQ(symbolPtr, lookupPtr);

		symbolPtrs.pop_back();
		guards.pop_back();
	}
}

// Sibling scopes

TEST(scopes, second_scope_does_not_see_first_scope_names)
{
	Arena arena{};
	Names names{ arena };
	Scopes scopes{};
	
	std::string name{ "test" };
	NameId id{ names.Intern(name) };

	Symbol* symbol1{ arena.Create<Symbol>() };
	symbol1->nameId = id;
	Symbol* symbol2{ arena.Create<Symbol>() };
	symbol2->nameId = id;
	std::uintptr_t symbol2Ptr{ reinterpret_cast<std::uintptr_t>(symbol2) };

	{
		ScopeGuard guard{ scopes };
		scopes.Declare(id, symbol1);
	}

	{
		ScopeGuard guard{ scopes };
		CHECK(!scopes.Declare(id, symbol2));
		
		std::uintptr_t lookupPtr{ reinterpret_cast<std::uintptr_t>(scopes.Lookup(id)) };
		CHECK_EQ(symbol2Ptr, lookupPtr);
	}
}

TEST(scopes, sibling_scopes_leave_depth_unchanged)
{
	Scopes scopes{};
	ScopeGuard outerGuard{ scopes };

	const std::size_t startDepth{ scopes.Depth() };

	std::size_t prevDepth;
	for (std::size_t i{ 0 }; i < 1000; ++i)
	{
		ScopeGuard innerGuard{ scopes };
		std::size_t innerDepth{ scopes.Depth() };
		
		if (i > 0) CHECK_EQ(prevDepth, innerDepth);

		prevDepth = innerDepth;
	}

	std::size_t endDepth{ scopes.Depth() };
	CHECK_EQ(startDepth, endDepth);
}

// Guard

TEST(scopes, guard_pushes_and_pops)
{
	Scopes scopes{};

	const std::size_t startDepth{ scopes.Depth() };

	{
		ScopeGuard guard{ scopes };
		std::size_t guardDepth{ scopes.Depth() };
		CHECK_EQ(guardDepth, startDepth + 1);
	}

	std::size_t endDepth{ scopes.Depth() };
	CHECK_EQ(startDepth, endDepth);
}

TEST(scopes, guard_pops_on_early_return)
{
	Scopes scopes{};

	const std::size_t startDepth{ scopes.Depth() };

	GuardReturnEarly(scopes, true);

	std::size_t endDepth{ scopes.Depth() };
	CHECK_EQ(startDepth, endDepth);
}

// Scale

TEST(scopes, ten_thousand_names_in_one_scope)
{
	constexpr std::size_t iterations{ 10'000 };

	Arena arena{};
	Names names{ arena };
	Scopes scopes{};
	ScopeGuard guard{ scopes };

	std::string nameBase{ "test" };
	std::vector<NameId> nameIds{};
	nameIds.reserve(iterations);
	std::vector<std::uintptr_t> symbolPtrs{};
	symbolPtrs.reserve(iterations);

	for (std::size_t i{ 0 }; i < iterations; ++i)
	{
		std::string name{ nameBase + std::to_string(i) };
		NameId id{ names.Intern(name) };
		nameIds.push_back(id);

		Symbol* symbol{ arena.Create<Symbol>() };
		symbol->nameId = id;
		symbolPtrs.push_back(reinterpret_cast<std::uintptr_t>(symbol));

		scopes.Declare(id, symbol);
	}

	for (std::size_t i{ 0 }; i < iterations; ++i)
	{
		std::uintptr_t symbolPtr{ symbolPtrs[i] };
		std::uintptr_t lookupPtr{ reinterpret_cast<std::uintptr_t>(scopes.Lookup(nameIds[i])) };
		CHECK_EQ(symbolPtr, lookupPtr);
	}
}

TEST(scopes, one_thousand_nested_scopes)
{
	constexpr std::size_t depth{ 1000 };

	Arena arena{};
	Names names{ arena };
	Scopes scopes{};
	std::deque<ScopeGuard> guards{};
	guards.emplace_back(scopes);

	std::string nameBase{ "test" };
	NameId outerId{ names.Intern(nameBase + "0") };

	Symbol* symbol{ arena.Create<Symbol>() };
	symbol->nameId = outerId;
	std::uintptr_t outerSymbolPtr{ reinterpret_cast<std::uintptr_t>(symbol) };
	scopes.Declare(outerId, symbol);

	for (std::size_t i{ 1 }; i < depth; ++i)
	{
		guards.emplace_back(scopes);
		NameId id{ names.Intern(nameBase + std::to_string(i)) };
		
		symbol = arena.Create<Symbol>();
		symbol->nameId = id;
		scopes.Declare(id, symbol);
	}

	std::uintptr_t lookupPtr{ reinterpret_cast<std::uintptr_t>(scopes.Lookup(outerId)) };
	CHECK_EQ(outerSymbolPtr, lookupPtr);
}

// Identity

TEST(scopes, returned_symbol_is_exact)
{
	Arena arena{};
	Names names{ arena };
	Scopes scopes{};
	ScopeGuard guard{ scopes };

	std::string name{ "test" };
	NameId id{ names.Intern(name) };

	Symbol* symbol{ arena.Create<Symbol>() };
	symbol->nameId = id;
	std::uintptr_t symbolPtr{ reinterpret_cast<std::uintptr_t>(symbol) };

	scopes.Declare(id, symbol);

	std::uintptr_t lookupPtr{ reinterpret_cast<std::uintptr_t>(scopes.Lookup(id)) };
	CHECK_EQ(symbolPtr, lookupPtr);
}

TEST(scopes, lookup_after_all_popped_returns_null)
{
	Arena arena{};
	Names names{ arena };
	Scopes scopes{};

	NameId id;
	{
		ScopeGuard guard{ scopes };

		std::string name{ "test" };
		id = names.Intern(name);

		Symbol* symbol{ arena.Create<Symbol>() };
		symbol->nameId = id;
		scopes.Declare(id, symbol);
	}

	CHECK(!scopes.Lookup(id));
}