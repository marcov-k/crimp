#include "../framework/test.h"

#include "ast/ast.h"
#include "checker/symbols.h"
#include "checker/types.h"
#include "common/arena.h"
#include "common/span.h"
#include "lexer/tokens.h"

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <type_traits>
#include <vector>

namespace
{
	template<typename T> requires std::is_pointer_v<T>
	bool IsAligned(T ptr, std::size_t alignment)
	{
		return reinterpret_cast<std::uintptr_t>(ptr) % alignment == 0;
	}
}

// Alignment

TEST(arena, alignment_char_then_double)
{
	Arena arena{};

	char* charPtr{ arena.Create<char>('a') };
	double* doublePtr{ arena.Create<double>(1.0) };

	CHECK(IsAligned(charPtr, alignof(char)));
	CHECK(IsAligned(doublePtr, alignof(double)));
}

TEST(arena, alignment_various)
{
#pragma warning(push)
#pragma warning(disable: 4324)
	struct alignas(32) AlignedStruct32 {};
	struct alignas(64) AlignedStruct64 {};
#pragma warning(pop)

	Arena arena{};

	char* charPtr{ arena.Create<char>('a') };
	std::uint16_t* uint16Ptr{ arena.Create<std::uint16_t>(std::uint16_t{ 1 }) };
	int* intPtr{ arena.Create<int>(1) };
	double* doublePtr{ arena.Create<double>(1.0) };
	AlignedStruct32* aligned32Ptr{ arena.Create<AlignedStruct32>() };
	AlignedStruct64* aligned64Ptr{ arena.Create<AlignedStruct64>() };

	CHECK(IsAligned(charPtr, alignof(char)));
	CHECK(IsAligned(uint16Ptr, alignof(std::uint16_t)));
	CHECK(IsAligned(intPtr, alignof(int)));
	CHECK(IsAligned(doublePtr, alignof(double)));
	CHECK(IsAligned(aligned32Ptr, alignof(AlignedStruct32)));
	CHECK(IsAligned(aligned64Ptr, alignof(AlignedStruct64)));
}

TEST(arena, alignment_same_different_sizes)
{
	constexpr std::size_t alignment{ 4 };

	Arena arena{};

#pragma warning(push)
#pragma warning(disable: 4324)
	struct alignas(alignment) Size1
	{
		char data1;
	};
	struct alignas(alignment) Size2
	{
		char data1;
		char data2;
	};
	struct alignas(alignment) Size3
	{
		char data1;
		char data2;
		char data3;
	};
	struct alignas(alignment) Size4
	{
		char data1;
		char data2;
		char data3;
		char data4;
	};
	struct alignas(alignment) Size8
	{
		Size4 data1;
		Size4 data2;
	};
	struct alignas(alignment) Size16
	{
		Size8 data1;
		Size8 data2;
	};
	struct alignas(alignment) Size24
	{
		Size4 data1;
		Size4 data2;
		Size4 data3;
	};
#pragma warning(pop)

	for (std::size_t i{ 0 }; i < 1000 / 7; ++i)
	{
		Size1* size1Ptr{ arena.Create<Size1>() };
		Size2* size2Ptr{ arena.Create<Size2>() };
		Size3* size3Ptr{ arena.Create<Size3>() };
		Size4* size4Ptr{ arena.Create<Size4>() };
		Size8* size8Ptr{ arena.Create<Size8>() };
		Size16* size16Ptr{ arena.Create<Size16>() };
		Size24* size24Ptr{ arena.Create<Size24>() };

		CHECK(IsAligned(size1Ptr, alignment));
		CHECK(IsAligned(size2Ptr, alignment));
		CHECK(IsAligned(size3Ptr, alignment));
		CHECK(IsAligned(size4Ptr, alignment));
		CHECK(IsAligned(size8Ptr, alignment));
		CHECK(IsAligned(size16Ptr, alignment));
		CHECK(IsAligned(size24Ptr, alignment));
	}
}

// Overlap and start

TEST(arena, allocate_mixed_objects)
{
	Arena arena{};

	struct IntPair
	{
		int value1{};
		int value2{};
	};

	int object1{ 4 };
	double object2{ 2.5 };
	IntPair object3{ 7, 2 };
	std::size_t object4{ 100 };

	int* object1Ptr{ arena.Create<int>(object1) };
	double* object2Ptr{ arena.Create<double>(object2) };
	IntPair* object3Ptr{ arena.Create<IntPair>(object3) };
	std::size_t* object4Ptr{ arena.Create<std::size_t>(object4) };

	CHECK(*object1Ptr == object1);
	CHECK(*object2Ptr == object2);
	CHECK(object3Ptr->value1 == object3.value1 && object3Ptr->value2 == object3.value2);
	CHECK(*object4Ptr == object4);
}

TEST(arena, consecutive_allocations_no_overlap)
{
	Arena arena{};

	std::uintptr_t alloc1Ptr{ reinterpret_cast<std::uintptr_t>(arena.Create<double>(2.5)) };
	std::uintptr_t alloc2Ptr{ reinterpret_cast<std::uintptr_t>(arena.Create<double>(7.2)) };

	CHECK(alloc2Ptr >= alloc1Ptr + sizeof(double));
}

TEST(arena, adjacent_arrays_no_overlap)
{
	Arena arena{};

	int array1[4]{ 1, 2, 3, 4 };
	int array2[3]{ 1, 2, 3 };

	int* arenaArray1{ arena.CopyArray<int>(array1) };
	int* arenaArray2{ arena.CopyArray<int>(array2) };
	std::uintptr_t array1Ptr{ reinterpret_cast<std::uintptr_t>(arenaArray1) };
	std::uintptr_t array2Ptr{ reinterpret_cast<std::uintptr_t>(arenaArray2) };

	CHECK(array2Ptr >= array1Ptr + sizeof(array1));

	for (std::size_t i{ 0 }; i < sizeof(array1) / sizeof(array1[0]); ++i)
	{
		CHECK(arenaArray1[i] == array1[i]);
	}

	for (std::size_t i{ 0 }; i < sizeof(array2) / sizeof(array2[0]); ++i)
	{
		CHECK(arenaArray2[i] == array2[i]);
	}
}

// Growth

TEST(arena, small_objects_1MB)
{
	constexpr std::size_t items{ 1024 * 1024 / 8 };

	Arena arena{};

	std::vector<double*> ptrs{};
	ptrs.reserve(items);

	for (std::size_t i{ 0 }; i < items; ++i)
	{
		double* ptr{ arena.Create<double>(static_cast<double>(i)) };

		CHECK(IsAligned(ptr, alignof(double)));

		ptrs.push_back(ptr);
	}

	std::uintptr_t firstPtr{ reinterpret_cast<std::uintptr_t>(ptrs[0]) };
	std::uintptr_t lastPtr{ reinterpret_cast<std::uintptr_t>(ptrs.back()) };

	CHECK(lastPtr > firstPtr + items * 8);

	for (std::size_t i{ 0 }; i < items; ++i)
	{
		CHECK(*ptrs[i] == static_cast<double>(i));
	}
}

TEST(arena, allocation_straddling_block_boundary)
{
	constexpr std::size_t firstBlockItems{ static_cast<std::size_t>(64) * 1024 / sizeof(std::uint16_t) - 1 };

	Arena arena{};

	std::vector<std::uint16_t*> firstBlockPtrs{};
	firstBlockPtrs.reserve(firstBlockItems);

	for (std::size_t i{ 0 }; i < firstBlockItems; ++i)
	{
		firstBlockPtrs.push_back(arena.Create<std::uint16_t>(static_cast<std::uint16_t>(i)));
	}

	constexpr double straddledValue{ 12.5 };
	double* straddledPtr{ arena.Create<double>(straddledValue) };

	for (std::size_t i{ 0 }; i < firstBlockItems; ++i)
	{
		CHECK(*firstBlockPtrs[i] == static_cast<std::uint16_t>(i));
	}

	CHECK(*straddledPtr == straddledValue);
	
	std::uintptr_t firstPtr{ reinterpret_cast<std::uintptr_t>(firstBlockPtrs[0]) };
	std::uintptr_t straddledUintPtr{ reinterpret_cast<std::uintptr_t>(straddledPtr) };

	CHECK(straddledUintPtr > firstPtr + 64 * 1024);
	CHECK(IsAligned(straddledPtr, alignof(double)));
}

TEST(arena, first_allocation_new_block_realigns)
{
	constexpr std::size_t items{ static_cast<std::size_t>(64) * 1024 / sizeof(double) };

	Arena arena{};

	std::uintptr_t firstBlockEndPtr{ 0 };
	for (std::size_t i{ 0 }; i < items; ++i)
	{
		double* ptr{ arena.Create<double>(static_cast<double>(i)) };
		if (i + 1 == items) firstBlockEndPtr = reinterpret_cast<std::uintptr_t>(ptr);
	}

	double* newBlockPtr{ arena.Create<double>(12.5) };
	
	CHECK(IsAligned(newBlockPtr, alignof(double)));
	CHECK(reinterpret_cast<std::uintptr_t>(newBlockPtr) > firstBlockEndPtr + sizeof(double));
}

TEST(arena, first_pointer_same_after_100k_allocations)
{
	Arena arena{};

	volatile double* firstPtr{ arena.Create<double>(12.5) };
	std::uintptr_t firstPtrAddress{ reinterpret_cast<std::uintptr_t>(firstPtr) };

	for (std::size_t i{ 0 }; i < 100'000; ++i)
	{
		[[maybe_unused]] volatile double* discard{ arena.Create<double>(static_cast<double>(i)) };
	}

	CHECK(reinterpret_cast<std::uintptr_t>(firstPtr) == firstPtrAddress);
}

// Edges

TEST(arena, allocation_larger_than_block)
{
	constexpr std::size_t items{ static_cast<std::size_t>(65) * 1024 / sizeof(double) };

	Arena arena{};

	struct LargeStruct
	{
		double data[items];
	};
	static_assert(sizeof(LargeStruct) > 64 * 1024);
	static_assert(std::is_trivially_destructible_v<LargeStruct>);

	LargeStruct* structPtr{ arena.Create<LargeStruct>() };

	for (std::size_t i{ 0 }; i < items; ++i)
	{
		structPtr->data[i] = static_cast<double>(i);
	}

	CHECK(IsAligned(structPtr, alignof(LargeStruct)));

	for (std::size_t i{ 0 }; i < items; ++i)
	{
		CHECK(structPtr->data[i] == static_cast<double>(i));
	}
}

TEST(arena, allocation_one_smaller_than_block)
{
	constexpr std::size_t items{ 64 * 1024 - 1 };

	Arena arena{};

	struct LargeStruct
	{
		char data[items];
	};
	static_assert(sizeof(LargeStruct) == items);
	static_assert(std::is_trivially_destructible_v<LargeStruct>);

	LargeStruct* structPtr{ arena.Create<LargeStruct>() };
	for (std::size_t i{ 0 }; i < items; ++i)
	{
		structPtr->data[i] = static_cast<char>(i);
	}

	constexpr double value{ 12.5 };
	double* ptr{ arena.Create<double>(value) };

	CHECK(*ptr == value);
	CHECK(IsAligned(ptr, alignof(double)));

	for (std::size_t i{ 0 }; i < items; ++i)
	{
		CHECK(structPtr->data[i] == static_cast<char>(i));
	}
}

TEST(arena, allocation_same_size_as_block)
{
	constexpr std::size_t items{ 64 * 1024 };

	Arena arena{};

	struct LargeStruct
	{
		char data[items];
	};
	static_assert(sizeof(LargeStruct) == items);
	static_assert(std::is_trivially_destructible_v<LargeStruct>);

	LargeStruct* structPtr{ arena.Create<LargeStruct>() };
	for (std::size_t i{ 0 }; i < items; ++i)
	{
		structPtr->data[i] = static_cast<char>(i);
	}

	constexpr double value{ 10.2 };
	double* ptr{ arena.Create<double>(value) };

	CHECK(*ptr == value);
	CHECK(IsAligned(ptr, alignof(double)));

	for (std::size_t i{ 0 }; i < items; ++i)
	{
		CHECK(structPtr->data[i] == static_cast<char>(i));
	}
}

TEST(arena, allocation_one_larger_than_block)
{
	constexpr std::size_t items{ 64 * 1024 + 1 };

	Arena arena{};

	struct LargeStruct
	{
		char data[items];
	};
	static_assert(sizeof(LargeStruct) == items);
	static_assert(std::is_trivially_destructible_v<LargeStruct>);

	LargeStruct* structPtr{ arena.Create<LargeStruct>() };
	for (std::size_t i{ 0 }; i < items; ++i)
	{
		structPtr->data[i] = static_cast<char>(i);
	}

	constexpr double value{ 9.4 };
	double* ptr{ arena.Create<double>(value) };

	CHECK(*ptr == value);
	CHECK(IsAligned(ptr, alignof(double)));

	for (std::size_t i{ 0 }; i < items; ++i)
	{
		CHECK(structPtr->data[i] == static_cast<char>(i));
	}
}

TEST(arena, one_size_allocation_then_block_size_allocation)
{
	constexpr std::size_t size{ 64 * 1024 };
	constexpr std::size_t items{ size / sizeof(double) };

	Arena arena{};

	struct LargeStruct
	{
		double data[items];
	};
	static_assert(sizeof(LargeStruct) == size);
	static_assert(std::is_trivially_destructible_v<LargeStruct>);

	constexpr char firstValue{ 'a' };
	char* firstAlloc{ arena.Create<char>(firstValue) };

	LargeStruct* structPtr{ arena.Create<LargeStruct>() };
	for (std::size_t i{ 0 }; i < items; ++i)
	{
		structPtr->data[i] = static_cast<double>(i);
	}

	CHECK(*firstAlloc == firstValue);

	CHECK(reinterpret_cast<std::uintptr_t>(structPtr) > reinterpret_cast<std::uintptr_t>(firstAlloc) + sizeof(char));

	for (std::size_t i{ 0 }; i < items; ++i)
	{
		CHECK(structPtr->data[i] == static_cast<double>(i));
	}
}

// Arrays

TEST(arena, create_array_empty)
{
	Arena arena{};

	double* array{ arena.CreateArray<double>(0) };

	CHECK(array == nullptr);
}

TEST(arena, copy_array_empty)
{
	Arena arena{};

	double* array{ arena.CopyArray<double>(std::span<const double>{}) };

	CHECK(array == nullptr);
}

TEST(arena, create_array_reads_back_zeroes)
{
	constexpr std::size_t items{ 4 };

	Arena arena{};

	int* array{ arena.CreateArray<int>(items) };

	for (std::size_t i{ 0 }; i < items; ++i)
	{
		CHECK(array[i] == 0);
	}
}

TEST(arena, copy_array_roundtrips_ints)
{
	Arena arena{};

	std::vector<int> vec{ 2, 4, 1, 8 };

	int* array{ arena.CopyArray<int>(vec) };

	for (std::size_t i{ 0 }; i < vec.size(); ++i)
	{
		CHECK(array[i] == vec[i]);
	}
}

TEST(arena, copy_array_roundtrips_pointers)
{
	Arena arena{};

	std::vector<int> values{ 4, 8, 1, 2 };

	std::vector<int*> ptrVec{};
	ptrVec.reserve(values.size());
	for (std::size_t i{ 0 }; i < values.size(); ++i)
	{
		ptrVec.push_back(&values[i]);
	}

	int** arenaPtrArray{ arena.CopyArray<int*>(ptrVec) };

	for (std::size_t i{ 0 }; i < values.size(); ++i)
	{
		CHECK(arenaPtrArray[i] == ptrVec[i]);
		CHECK(*arenaPtrArray[i] == values[i]);
	}
}

TEST(arena, copy_array_roundtrips_structs)
{
	Arena arena{};

	struct TestStruct
	{
		double value1;
		int value2;
	};
	static_assert(std::is_trivially_destructible_v<TestStruct>);

	std::vector<TestStruct> vec{ { 2.5, 3 }, { 1.2, 5 }, { 7.3, 10 } };

	TestStruct* array{ arena.CopyArray<TestStruct>(vec) };

	for (std::size_t i{ 0 }; i < vec.size(); ++i)
	{
		CHECK(array[i].value1 == vec[i].value1);
		CHECK(array[i].value2 == vec[i].value2);
	}
}

TEST(arena, copy_array_changing_source)
{
	Arena arena{};

	struct TestStruct
	{
		double value1;
		int value2;
	};
	static_assert(std::is_trivially_destructible_v<TestStruct>);

	std::vector<TestStruct> reference{ { 2.5, 3 },{ 1.2, 5 },{ 7.3, 10 } };
	std::vector<TestStruct> source{ reference };

	TestStruct* arenaArray{ arena.CopyArray<TestStruct>(source) };

	for (TestStruct& item : source)
	{
		item.value1 = 0.5;
		item.value2 = 2;
	}

	for (std::size_t i{ 0 }; i < reference.size(); ++i)
	{
		CHECK(arenaArray[i].value1 == reference[i].value1);
		CHECK(arenaArray[i].value2 == reference[i].value2);
	}
}

TEST(arena, copy_array_text_with_embedded_null)
{
	Arena arena{};

	std::string text("a\0b", 3);

	char* arenaText{ arena.CopyArray<char>(std::span<const char>(text.data(), text.size())) };

	for (std::size_t i{ 0 }; i < text.size(); ++i)
	{
		CHECK(arenaText[i] == text[i]);
	}
}

// Construction

TEST(arena, create_default_initializes)
{
	constexpr double value1Default{ 5.5 };
	constexpr int value2Default{ 15 };

	Arena arena{};

	struct TestStruct
	{
		double value1{ value1Default };
		int value2{ value2Default };
	};

	TestStruct* arenaPtr{ arena.Create<TestStruct>() };

	CHECK(arenaPtr->value1 == value1Default);
	CHECK(arenaPtr->value2 == value2Default);
}

TEST(arena, create_fills_aggregate_in_order)
{
	constexpr double value1Assign{ 4.5 };
	constexpr double value2Assign{ 10.7 };

	Arena arena{};

	struct TestStruct
	{
		double value1{ 0.0 };
		double value2{ 0.0 };
	};

	TestStruct* arenaPtr{ arena.Create<TestStruct>(value1Assign, value2Assign) };

	CHECK(arenaPtr->value1 == value1Assign);
	CHECK(arenaPtr->value2 == value2Assign);
}

TEST(arena, create_no_default_initializers_zeroes)
{
	Arena arena{};

	struct TestStruct
	{
		int value1;
		int value2;
	};

	TestStruct* arenaPtr{ arena.Create<TestStruct>() };

	CHECK(arenaPtr->value1 == 0);
	CHECK(arenaPtr->value2 == 0);
}

TEST(arena, create_4kB_struct)
{
	constexpr std::size_t size{ 4 * 1024 };
	constexpr std::size_t items{ size / sizeof(double) };

	Arena arena{};

	struct LargeStruct
	{
		double data[items];
	};
	static_assert(sizeof(LargeStruct) == size);
	static_assert(std::is_trivially_destructible_v<LargeStruct>);

	LargeStruct* structPtr{ arena.Create<LargeStruct>() };
	for (std::size_t i{ 0 }; i < items; ++i)
	{
		structPtr->data[i] = static_cast<double>(i);
	}

	CHECK(IsAligned(structPtr, alignof(LargeStruct)));
	
	for (std::size_t i{ 0 }; i < items; ++i)
	{
		CHECK(structPtr->data[i] == static_cast<double>(i));
	}
}

// Independence

TEST(arena, arena_not_affected_by_other_arena_destruction)
{
	constexpr double value1{ 2.5 };
	constexpr int value2{ 5 };

	Arena arena{};

	double* value1Ptr{ arena.Create<double>(value1) };
	int* value2Ptr{ arena.Create<int>(value2) };

	{
		constexpr double arena2Value1{ 10.2 };
		constexpr int arena2Value2{ 8 };

		Arena arena2{};

		[[maybe_unused]] volatile double* arena2Ptr1{ arena2.Create<double>(arena2Value1) };
		[[maybe_unused]] volatile int* arena2Ptr2{ arena2.Create<int>(arena2Value2) };
	}

	CHECK(*value1Ptr == value1);
	CHECK(*value2Ptr == value2);
}

// Scale

TEST(arena, one_hundred_thousand_ints_summed_under_time_bound)
{
	constexpr auto timeLimit{ std::chrono::duration_cast<std::chrono::steady_clock::duration>(std::chrono::duration<double>{0.5}) };

	Arena arena{};

	auto start{ std::chrono::steady_clock::now() };
	std::size_t* sum{ arena.Create<std::size_t>(0) };
	for (std::size_t i{ 0 }; i < 99'999; ++i)
	{
		sum = arena.Create<std::size_t>(*sum + i);
	}
	auto time{ std::chrono::steady_clock::now() - start };

	CHECK(time < timeLimit);
}

// Compile-time

static_assert(std::is_trivially_destructible_v<AstProgram>);
static_assert(std::is_trivially_destructible_v<AstExpr>);
static_assert(std::is_trivially_destructible_v<AstStmt>);
static_assert(std::is_trivially_destructible_v<AstDecl>);

static_assert(std::is_trivially_destructible_v<Symbol>);
static_assert(std::is_trivially_destructible_v<Type>);
static_assert(std::is_trivially_destructible_v<Span>);
static_assert(std::is_trivially_destructible_v<Token>);

static_assert(!std::is_copy_assignable_v<Arena>);
static_assert(!std::is_copy_constructible_v<Arena>);
static_assert(!std::is_move_assignable_v<Arena>);
static_assert(!std::is_move_constructible_v<Arena>);