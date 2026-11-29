#pragma once

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <new>
#include <span>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

class Arena
{
public:
	Arena() = default;

	Arena(const Arena&) = delete;
	Arena& operator=(const Arena&) = delete;
	Arena(Arena&&) = delete;
	Arena& operator=(Arena&&) = delete;

	template<typename T, typename... Args> requires std::is_trivially_destructible_v<T>
	[[nodiscard]] T* Create(Args&&... args)
	{
		void* mem{ Alloc(sizeof(T), alignof(T)) };

		return ::new (mem) T(std::forward<Args>(args)...);
	}

	template<typename T> requires std::is_trivially_destructible_v<T>
	[[nodiscard]] T* CreateArray(std::size_t count)
	{
		if (count == 0) return nullptr;
		assert(count < SIZE_MAX / sizeof(T));

		void* mem{ Alloc(sizeof(T) * count, alignof(T)) };
		T* ptr{ static_cast<T*>(mem) };
		std::uninitialized_value_construct_n(ptr, count);

		return ptr;
	}

	template<typename T> requires std::is_trivially_destructible_v<T>
	[[nodiscard]] T* CopyArray(std::span<const T> data)
	{
		if (data.empty()) return nullptr;
		assert(data.size() < SIZE_MAX / sizeof(T));

		void* mem{ Alloc(sizeof(T) * data.size(), alignof(T)) };
		T* ptr{ static_cast<T*>(mem) };
		std::uninitialized_copy(data.begin(), data.end(), ptr);

		return ptr;
	}

private:
	static constexpr std::size_t BLOCK{ 64 * 1024 };

	std::vector<std::unique_ptr<char[]>> _blocks{};
	char* _cursor{ nullptr };
	char* _end{ nullptr };

	void* Alloc(std::size_t size, std::size_t alignment);
};

std::string_view CopyToArena(Arena& arena, std::string_view text);