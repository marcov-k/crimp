#include "../framework/test.h"

#include "checker/types.h"

#include <cstdint>
#include <type_traits>

// Singleton identity

TEST(types, int_singleton_identity)
{
	std::uintptr_t ptr1{ reinterpret_cast<std::uintptr_t>(IntType()) };
	std::uintptr_t ptr2{ reinterpret_cast<std::uintptr_t>(IntType()) };

	CHECK_EQ(ptr1, ptr2);
}

TEST(types, string_singleton_identity)
{
	std::uintptr_t ptr1{ reinterpret_cast<std::uintptr_t>(StringType()) };
	std::uintptr_t ptr2{ reinterpret_cast<std::uintptr_t>(StringType()) };

	CHECK_EQ(ptr1, ptr2);
}

TEST(types, void_singleton_identity)
{
	std::uintptr_t ptr1{ reinterpret_cast<std::uintptr_t>(VoidType()) };
	std::uintptr_t ptr2{ reinterpret_cast<std::uintptr_t>(VoidType()) };

	CHECK_EQ(ptr1, ptr2);
}

TEST(types, error_singleton_identity)
{
	std::uintptr_t ptr1{ reinterpret_cast<std::uintptr_t>(ErrorType()) };
	std::uintptr_t ptr2{ reinterpret_cast<std::uintptr_t>(ErrorType()) };

	CHECK_EQ(ptr1, ptr2);
}

TEST(types, type_pointers_all_unique)
{
	std::uintptr_t intPtr{ reinterpret_cast<std::uintptr_t>(IntType()) };
	std::uintptr_t stringPtr{ reinterpret_cast<std::uintptr_t>(StringType()) };
	std::uintptr_t voidPtr{ reinterpret_cast<std::uintptr_t>(VoidType()) };
	std::uintptr_t errorPtr{ reinterpret_cast<std::uintptr_t>(ErrorType()) };

	CHECK(intPtr != stringPtr);
	CHECK(intPtr != voidPtr);
	CHECK(intPtr != errorPtr);
	CHECK(stringPtr != voidPtr);
	CHECK(stringPtr != errorPtr);
	CHECK(voidPtr != errorPtr);
}

TEST(types, int_kind_matches_name)
{
	const Type* type{ IntType() };

	CHECK_EQ(type->kind, TypeKind::Int);
}

TEST(types, string_kind_matches_name)
{
	const Type* type{ StringType() };

	CHECK_EQ(type->kind, TypeKind::String);
}

TEST(types, void_kind_matches_name)
{
	const Type* type{ VoidType() };

	CHECK_EQ(type->kind, TypeKind::Void);
}

TEST(types, error_kind_matches_name)
{
	const Type* type{ ErrorType() };

	CHECK_EQ(type->kind, TypeKind::Error);
}

// Properties

TEST(types, int_properties)
{
	const Type* type{ IntType() };

	CHECK_EQ(type->size, 4);
	CHECK(type->isSigned);
	CHECK_TEXT_EQ("int", type->name);
}

TEST(types, string_properties)
{
	const Type* type{ StringType() };

	CHECK_EQ(type->size, 8);
	CHECK(!type->isSigned);
	CHECK_TEXT_EQ("string", type->name);
}

TEST(types, void_properties)
{
	const Type* type{ VoidType() };

	CHECK_EQ(type->size, 0);
	CHECK(!type->isSigned);
	CHECK_TEXT_EQ("void", type->name);
}

TEST(types, error_properties)
{
	const Type* type{ ErrorType() };

	CHECK_EQ(type->size, 0);
	CHECK(!type->isSigned);
	CHECK(type->name.empty());
}

// IsError

TEST(types, int_is_not_error)
{
	const Type* type{ IntType() };

	CHECK(!IsError(type));
}

TEST(types, string_is_not_error)
{
	const Type* type{ StringType() };

	CHECK(!IsError(type));
}

TEST(types, void_is_not_error)
{
	const Type* type{ VoidType() };

	CHECK(!IsError(type));
}

TEST(types, error_is_error)
{
	const Type* type{ ErrorType() };

	CHECK(IsError(type));
}

// IsCompatible

TEST(types, int_compatible_with_int)
{
	const Type* type{ IntType() };

	CHECK(IsCompatible(type, type));
}

TEST(types, string_compatible_with_string)
{
	const Type* type{ StringType() };

	CHECK(IsCompatible(type, type));
}

TEST(types, void_compatible_with_void)
{
	const Type* type{ VoidType() };

	CHECK(IsCompatible(type, type));
}

TEST(types, error_compatible_with_error)
{
	const Type* type{ ErrorType() };

	CHECK(IsCompatible(type, type));
}

TEST(types, error_and_int_compatible)
{
	const Type* intType{ IntType() };
	const Type* errorType{ ErrorType() };

	CHECK(IsCompatible(intType, errorType));
	CHECK(IsCompatible(errorType, intType));
}

TEST(types, error_and_string_compatible)
{
	const Type* stringType{ StringType() };
	const Type* errorType{ ErrorType() };

	CHECK(IsCompatible(stringType, errorType));
	CHECK(IsCompatible(errorType, stringType));
}

TEST(types, error_and_void_compatible)
{
	const Type* voidType{ VoidType() };
	const Type* errorType{ ErrorType() };

	CHECK(IsCompatible(voidType, errorType));
	CHECK(IsCompatible(errorType, voidType));
}

TEST(types, int_and_string_incompatible)
{
	const Type* intType{ IntType() };
	const Type* stringType{ StringType() };

	CHECK(!IsCompatible(intType, stringType));
	CHECK(!IsCompatible(stringType, intType));
}

TEST(types, int_and_void_incompatible)
{
	const Type* intType{ IntType() };
	const Type* voidType{ VoidType() };

	CHECK(!IsCompatible(intType, voidType));
	CHECK(!IsCompatible(voidType, intType));
}

TEST(types, string_and_void_incompatible)
{
	const Type* stringType{ StringType() };
	const Type* voidType{ VoidType() };

	CHECK(!IsCompatible(stringType, voidType));
	CHECK(!IsCompatible(voidType, stringType));
}

// Compile-time

static_assert(std::is_trivially_destructible_v<Type>);

static_assert(std::is_same_v<std::invoke_result_t<decltype(IntType)>, const Type*>);
static_assert(std::is_same_v<std::invoke_result_t<decltype(StringType)>, const Type*>);
static_assert(std::is_same_v<std::invoke_result_t<decltype(VoidType)>, const Type*>);
static_assert(std::is_same_v<std::invoke_result_t<decltype(ErrorType)>, const Type*>);