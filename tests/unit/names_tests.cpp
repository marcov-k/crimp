#include "../framework/test.h"

#include "checker/names.h"
#include "common/arena.h"
#include "common/span.h"
#include "diagnostics/source_map.h"

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

TEST(names, two_entries_same_text)
{
	Arena arena{};
	Names names{ arena };

	std::string text{ "abc" };

	NameId id1{ names.Intern(text) };
	NameId id2{ names.Intern(text) };

	CHECK_EQ(id1, id2);
}

TEST(names, two_entries_different_text)
{
	Arena arena{};
	Names names{ arena };

	NameId id1{ names.Intern("abc") };
	NameId id2{ names.Intern("cba") };

	CHECK(id1 != id2);
}

TEST(names, intern_dangling_key)
{
	constexpr const char* text{ "hello" };

	Arena arena{};
	Names names{ arena };

	NameId id;
	{
		std::string textInput{ text };
		id = names.Intern(textInput);
	}

	CHECK_TEXT_EQ(text, names.Text(id));
}

TEST(names, intern_dangling_key_40)
{
	std::string text{};
	text.append(40, 'a');

	Arena arena{};
	Names names{ arena };

	NameId id;
	{
		std::string textInput{ text };
		id = names.Intern(textInput);
	}

	CHECK_TEXT_EQ(text, names.Text(id));
}

TEST(names, intern_1k_times_returns_same_pointer)
{
	Arena arena{};
	Names names{ arena };

	std::string text{ "abc" };
	NameId id{ names.Intern(text) };

	const std::uintptr_t originalPtr{ reinterpret_cast<std::uintptr_t>(names.Text(id).data()) };
	for (std::size_t i{ 0 }; i < 1000; ++i)
	{
		id = names.Intern(text);
		CHECK_EQ(originalPtr, reinterpret_cast<std::uintptr_t>(names.Text(id).data()));
	}
}

TEST(names, rehash_pointer_remains_valid)
{
	constexpr std::size_t iterations{ 5000 };

	Arena arena{};
	Names names{ arena };

	std::string text{ "hello" };
	NameId id{ names.Intern(text) };

	const std::uintptr_t originalPtr{ reinterpret_cast<std::uintptr_t>(names.Text(id).data()) };
	for (std::size_t i{ 0 }; i < iterations; ++i)
	{
		names.Intern("n" + std::to_string(i));
	}

	CHECK_EQ(originalPtr, reinterpret_cast<std::uintptr_t>(names.Text(id).data()));
}

TEST(names, intern_empty)
{
	Arena arena{};
	Names names{ arena };

	std::string text{ "" };
	NameId id{ names.Intern(text) };

	CHECK_TEXT_EQ(text, names.Text(id));
}

TEST(names, intern_empty_then_nonempty)
{
	Arena arena{};
	Names names{ arena };

	std::string text1{ "" };
	std::string text2{ "hello" };
	NameId id1{ names.Intern(text1) };
	NameId id2{ names.Intern(text2) };

	CHECK(id1 != id2);
	CHECK_TEXT_EQ(text1, names.Text(id1));
	CHECK_TEXT_EQ(text2, names.Text(id2));
}

TEST(names, intern_embedded_null)
{
	Arena arena{};
	Names names{ arena };

	std::string referenceText("a\0b", 3);

	std::string falseText1{ "a" };
	std::string falseText2("a\0", 2);
	std::string falseText3("a\0c", 3);
	std::string falseText4{ "" };

	NameId referenceId{ names.Intern(referenceText) };
	
	NameId falseId1{ names.Intern(falseText1) };
	NameId falseId2{ names.Intern(falseText2) };
	NameId falseId3{ names.Intern(falseText3) };
	NameId falseId4{ names.Intern(falseText4) };

	CHECK_TEXT_EQ(referenceText, names.Text(referenceId));
	
	CHECK(referenceId != falseId1);
	CHECK(referenceId != falseId2);
	CHECK(referenceId != falseId3);
	CHECK(referenceId != falseId4);
}

TEST(names, intern_length_1)
{
	Arena arena{};
	Names names{ arena };

	std::string text{ "a" };

	NameId id{ names.Intern(text) };

	CHECK_TEXT_EQ(text, names.Text(id));
}

TEST(names, intern_length_15)
{
	Arena arena{};
	Names names{ arena };

	std::string text{};
	text.append(15, 'a');

	NameId id{ names.Intern(text) };

	CHECK_TEXT_EQ(text, names.Text(id));
	CHECK_EQ(id, names.Intern(text));
}

TEST(names, intern_length_16)
{
	Arena arena{};
	Names names{ arena };

	std::string text{};
	text.append(16, 'a');

	NameId id{ names.Intern(text) };

	CHECK_TEXT_EQ(text, names.Text(id));
	CHECK_EQ(id, names.Intern(text));
}

TEST(names, intern_length_17)
{
	Arena arena{};
	Names names{ arena };

	std::string text{};
	text.append(17, 'a');

	NameId id{ names.Intern(text) };

	CHECK_TEXT_EQ(text, names.Text(id));
	CHECK_EQ(id, names.Intern(text));
}

TEST(names, intern_length_40)
{
	Arena arena{};
	Names names{ arena };

	std::string text{};
	text.append(40, 'a');

	NameId id{ names.Intern(text) };

	CHECK_TEXT_EQ(text, names.Text(id));
	CHECK_EQ(id, names.Intern(text));
}

TEST(names, intern_length_10k)
{
	Arena arena{};
	Names names{ arena };

	std::string text{};
	text.append(10'000, 'a');

	NameId id{ names.Intern(text) };

	CHECK_TEXT_EQ(text, names.Text(id));
	CHECK_EQ(id, names.Intern(text));
}

TEST(names, rehash_recheck_ids)
{
	constexpr std::size_t iterations{ 5000 };

	Arena arena{};
	Names names{ arena };

	std::vector<NameId> ids{};
	ids.reserve(iterations);
	std::vector<std::string> texts{};
	texts.reserve(iterations);

	for (std::size_t i{ 0 }; i < iterations; ++i)
	{
		std::string text{ "n" + std::to_string(i) };
		ids.push_back(names.Intern(text));
		texts.push_back(text);
	}

	for (std::size_t i{ 0 }; i < iterations; ++i)
	{
		CHECK_EQ(ids[i], names.Intern(texts[i]));
	}
}

TEST(names, differing_case)
{
	Arena arena{};
	Names names{ arena };

	std::string text1{ "abc" };
	std::string text2{ "aBc" };

	NameId id1{ names.Intern(text1) };
	NameId id2{ names.Intern(text2) };

	CHECK(id1 != id2);
	CHECK_TEXT_EQ(text1, names.Text(id1));
	CHECK_TEXT_EQ(text2, names.Text(id2));
}

TEST(names, differing_prefix)
{
	Arena arena{};
	Names names{ arena };

	std::string text1{ "abc" };
	std::string text2{ "bc" };

	NameId id1{ names.Intern(text1) };
	NameId id2{ names.Intern(text2) };

	CHECK(id1 != id2);
	CHECK_TEXT_EQ(text1, names.Text(id1));
	CHECK_TEXT_EQ(text2, names.Text(id2));
}

TEST(names, differing_suffix)
{
	Arena arena{};
	Names names{ arena };

	std::string text1{ "abc" };
	std::string text2{ "ab" };

	NameId id1{ names.Intern(text1) };
	NameId id2{ names.Intern(text2) };

	CHECK(id1 != id2);
	CHECK_TEXT_EQ(text1, names.Text(id1));
	CHECK_TEXT_EQ(text2, names.Text(id2));
}

TEST(names, intern_by_span_equals_intern_by_string)
{
	Arena arena{};
	Names names{ arena };

	SourceMap source{};

	std::string text{ "hello world" };
	FileId fileId{ source.Add("test.crimp", text) };
	Span span{ fileId, 0, text.size() };

	NameId stringId{ names.Intern(text) };
	NameId spanId{ names.Intern(span, source) };

	CHECK_EQ(stringId, spanId);
}

TEST(names, intern_by_span_equals_string)
{
	Arena arena{};
	Names names{ arena };

	SourceMap source{};

	std::string text{ "hello world" };
	FileId fileId{ source.Add("test.crimp", text) };
	Span span{ fileId, 0, text.size() };

	NameId id{ names.Intern(span, source) };

	CHECK_TEXT_EQ(text, names.Text(id));
}

TEST(names, zero_width_span_equals_empty_string)
{
	Arena arena{};
	Names names{ arena };

	SourceMap source{};

	std::string text{ "hello world" };
	FileId fileId{ source.Add("test.crimp", text) };
	Span span{ fileId, 0, 0 };

	NameId spanId{ names.Intern(span, source) };
	NameId stringId{ names.Intern("") };

	CHECK_EQ(spanId, stringId);
	CHECK_TEXT_EQ("", names.Text(spanId));
}

TEST(names, returned_view_valid_after_names_destroyed)
{
	Arena arena{};

	std::string text{ "hello world" };
	std::string_view view;

	{
		Names names{ arena };

		NameId id{ names.Intern(text) };
		view = names.Text(id);
	}

	CHECK_TEXT_EQ(text, view);
}

TEST(names, two_names_on_one_arena)
{
	Arena arena{};
	Names names1{ arena };
	Names names2{ arena };

	std::string text1{ "hello" };
	std::string text2{ "world" };
	NameId id1{ names1.Intern(text1) };
	NameId id2{ names2.Intern(text2) };

	CHECK_EQ(id1, id2);
	CHECK(names1.Text(id1) != names2.Text(id2));
}