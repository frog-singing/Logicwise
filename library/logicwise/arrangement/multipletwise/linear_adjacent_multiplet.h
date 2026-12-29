// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/arrangement/type.h>
#include <logicwise/index/type.h>
#include <logicwise/semantics/guard/safe_integer_cast.h>
#include <logicwise/arrangement/elementwise/element.h>
#include <logicwise/arrangement/pairwise/linear_adjacent_pair.h>
#include <cstddef> //用于 std::size_t
#include <cassert> //用于 assert
#include <concepts> //用于 std::integral，C++20标准


//逻辑导向::细节
namespace logicwise::detail
{
	//排布::逐多元组 arrangement::multipletwise================================================================================

	//单向线性相邻多元组
	//主模板中 Arity 至少为 1
	template<std::size_t Arity>
	struct linear_adjacent_multiplet_impl : multipletwise_arrangement_tag
	{
		using type = linear_adjacent_multiplet_impl;

		static constexpr std::size_t arity{ Arity };

		using extent_type = Extent1D;
		using index_trait = IndexTrait<arity>;
		using index_type = typename index_trait::index_type;
		using index_integer_type = int;

		static constexpr auto WindowSize{ safe_integer_cast<index_integer_type>(arity) };

		static constexpr std::size_t index_count(extent_type extent) noexcept
		{
			const std::size_t extent_i{ extent.i() };
			return extent_i < arity ? 0 : extent_i - arity + 1;
		}

		static constexpr auto unrank(extent_type extent, std::size_t scalar_index) noexcept
		{
			assert(scalar_index < index_count(extent) && "[logicwise] Scalar index out of range.");

			index_type index{};
			std::size_t index_current{ scalar_index };

			for (std::size_t i{ 0 }; i < arity; ++i)
			{
				index[i] = index_current;
				++index_current;
			}

			return index;
		}

		static constexpr bool valid_index(extent_type extent, const index_type& index) noexcept
		{
			std::size_t index_current{ index[0] };
			if (index_current >= index_count(extent)) { return false; }

			for (std::size_t i{ 1 }; i < arity; ++i)
			{
				++index_current;
				if (index[i] != index_current) { return false; }
			}

			return true;
		}

		static constexpr std::size_t rank(extent_type extent, const index_type& index) noexcept
		{
			assert(valid_index(extent, index) && "[logicwise] Index out of bounds.");

			return index[0];
		}

		struct forward_index_traverser
		{
			const index_integer_type max_index_head;
			index_integer_type index_head{ 0 };

			forward_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr forward_index_traverser(extent_type extent) noexcept
				: max_index_head{ safe_integer_cast<index_integer_type>(extent.i()) - WindowSize }
			{}

			constexpr bool done() const noexcept { return index_head > max_index_head; }

			constexpr auto state() const noexcept
			{
				assert(!done() && index_head >= 0 && "[logicwise] Accessing illegal index.");

				std::size_t index_current{ static_cast<std::size_t>(index_head) };
				index_type index{};

				for (std::size_t i{ 0 }; i < arity; ++i)
				{
					index[i] = index_current;
					++index_current;
				}

				return index;
			}

			constexpr void step() noexcept { ++index_head; }
		};

		struct reverse_index_traverser
		{
			index_integer_type index_head;

			reverse_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr reverse_index_traverser(extent_type extent) noexcept
				: index_head{ safe_integer_cast<index_integer_type>(extent.i()) - WindowSize }
			{}

			constexpr bool done() const noexcept { return index_head < 0; }

			constexpr auto state() const noexcept
			{
				assert(!done() && "[logicwise] Accessing illegal index.");

				std::size_t index_current{ static_cast<std::size_t>(index_head) };
				index_type index{};

				for (std::size_t i{ 0 }; i < arity; ++i)
				{
					index[i] = index_current;
					++index_current;
				}

				return index;
			}

			constexpr void step() noexcept { --index_head; }
		};

		using fast_index_traverser = reverse_index_traverser;
		using light_index_traverser = reverse_index_traverser;

	};

	template<>
	struct linear_adjacent_multiplet_impl<0> : multipletwise_arrangement_tag
	{
		using type = linear_adjacent_multiplet_impl;

		static constexpr std::size_t arity{ 0 };

		using extent_type = Extent1D;
		using index_trait = IndexTrait0D;
		using index_type = typename index_trait::index_type;
		using index_integer_type = int;

		static constexpr std::size_t index_count(extent_type extent) noexcept
		{
			return extent.i() + 1;
		}

		static constexpr auto unrank(extent_type extent, std::size_t scalar_index) noexcept
		{
			assert(scalar_index < index_count(extent) && "[logicwise] Scalar index out of range.");

			return index_type{};
		}

		static constexpr bool valid_index(extent_type, index_type) noexcept
		{
			return true;
		}

		//存在重复索引，不提供 rank 方法

		struct default_index_traverser
		{
			index_integer_type coordinate_i;

			default_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr default_index_traverser(extent_type extent) noexcept
				: coordinate_i{ safe_integer_cast<index_integer_type>(extent.i()) }
			{}

			constexpr bool done() const noexcept { return coordinate_i < 0; }

			constexpr auto state() const noexcept
			{
				assert(!done() && "[logicwise] Accessing illegal index.");

				return index_type{};
			}

			constexpr void step() noexcept { --coordinate_i; }
		};

		using forward_index_traverser	= default_index_traverser;
		using reverse_index_traverser	= default_index_traverser;
		using fast_index_traverser		= default_index_traverser;
		using light_index_traverser		= default_index_traverser;

	};

	template<> struct linear_adjacent_multiplet_impl<1> { using type = multipletwise_element; };
	template<> struct linear_adjacent_multiplet_impl<2> { using type = linear_adjacent_pair; };

	template<std::integral auto Arity> requires (Arity >= 0)
	using linear_adjacent_multiplet =
		typename linear_adjacent_multiplet_impl<static_cast<std::size_t>(Arity)>::type;

}
