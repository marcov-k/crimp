#include "../framework/test.h"

#include "../../src/common/arena.h"

#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace
{
	template<typename T> requires std::is_pointer_v<T>
	bool IsAligned(T ptr, std::size_t alignment)
	{
		return reinterpret_cast<std::uintptr_t>(ptr) % alignment == 0;
	}
}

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

TEST(arena, alignment_one_first)
{
	Arena arena{};

	char* charPtr{ arena.Create<char>('a') };
	
	CHECK(IsAligned(charPtr, 1));
}