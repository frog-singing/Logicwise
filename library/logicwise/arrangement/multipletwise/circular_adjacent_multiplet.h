// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/arrangement/type.h>
#include <logicwise/index/type.h>
#include <logicwise/semantics/guard/safe_integer_cast.h>
#include <logicwise/arrangement/nullwise/null.h>
#include <logicwise/arrangement/elementwise/element.h>
#include <logicwise/arrangement/pairwise/circular_adjacent_pair.h>
#include <cstddef> //用于 std::size_t
#include <algorithm> //用于 std::min
#include <cassert> //用于 assert
#include <concepts> //用于 std::integral，C++20标准


//逻辑导向::细节
namespace logicwise::detail
{
	//排布::逐多元组 arrangement::multipletwise================================================================================

	//单向环状相邻多元组
	//主模板中 Arity 至少为 1
	template<std::size_t Arity>
	struct circular_adjacent_multiplet_impl : multipletwise_arrangement_tag
	{
		using type = circular_adjacent_multiplet_impl;

		static constexpr std::size_t arity{ Arity };

		using extent_type = Extent1D;
		using index_trait = IndexTrait<arity>;
		using index_type = typename index_trait::index_type;
		using index_integer_type = int;

		static constexpr std::size_t index_count(extent_type extent) noexcept
		{
			return extent.i();
		}

		static constexpr auto unrank_impl(std::size_t extent_i, std::size_t scalar_index) noexcept
		{
			const std::size_t first_loop_size{ (std::min)(extent_i - scalar_index, arity) };
			index_type index{};
			std::size_t index_current{ scalar_index };

			for (std::size_t i{ 0 }; i < first_loop_size; ++i)
			{
				index[i] = index_current;
				++index_current;
			}

			std::size_t position{ first_loop_size };

			while (position < arity)
			{
				const std::size_t current_loop_size{ (std::min)(arity - position, extent_i) };

				for (std::size_t i{ 0 }; i < current_loop_size; ++i)
				{
					index[position] = i;
					++position;
				}
			}

			return index;
		}

		static constexpr auto unrank(extent_type extent, std::size_t scalar_index) noexcept
		{
			assert(scalar_index < index_count(extent) && "[logicwise] Scalar index out of range.");

			return unrank_impl(extent.i(), scalar_index);
		}

		static constexpr bool valid_index(extent_type extent, const index_type& index) noexcept
		{
			const std::size_t extent_i{ extent.i() };
			std::size_t index_current{ index[0] };
			if (index_current >= extent_i) { return false; }

			const std::size_t first_loop_size{ (std::min)(extent_i - index_current, arity) };

			for (std::size_t i{ 1 }; i < first_loop_size; ++i)
			{
				++index_current;
				if (index[i] != index_current) { return false; }				
			}

			std::size_t position{ first_loop_size };

			while (position < arity)
			{
				const std::size_t current_loop_size{ (std::min)(arity - position, extent_i) };

				for (std::size_t i{ 0 }; i < current_loop_size; ++i)
				{
					if (index[position] != i) { return false; }
					++position;
				}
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
			const index_integer_type extent_i;
			index_integer_type index_head{ 0 };

			forward_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr forward_index_traverser(extent_type extent) noexcept
				: extent_i{ safe_integer_cast<index_integer_type>(extent.i()) }
			{}

			constexpr bool done() const noexcept { return index_head >= extent_i; }

			constexpr auto state() const noexcept
			{
				assert(!done() && index_head >= 0 && "[logicwise] Accessing illegal index.");
				
				return unrank_impl
				(
					static_cast<std::size_t>(extent_i),
					static_cast<std::size_t>(index_head)
				);
			}

			constexpr void step() noexcept { ++index_head; }
		};

		struct reverse_index_traverser
		{
			const std::size_t extent_i;
			index_integer_type index_head;

			reverse_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr reverse_index_traverser(extent_type extent) noexcept
				: extent_i{ extent.i() }
				, index_head{ safe_integer_cast<index_integer_type>(extent_i) - 1 }
			{}

			constexpr bool done() const noexcept { return index_head < 0; }

			constexpr auto state() const noexcept
			{
				assert(!done() && "[logicwise] Accessing illegal index.");

				return unrank_impl
				(
					extent_i,
					static_cast<std::size_t>(index_head)
				);
			}

			constexpr void step() noexcept { --index_head; }
		};

		using fast_index_traverser = forward_index_traverser;
		using light_index_traverser = forward_index_traverser;

	};
	
	template<> struct circular_adjacent_multiplet_impl<0> { using type = multipletwise_null<1>; };
	template<> struct circular_adjacent_multiplet_impl<1> { using type = multipletwise_element; };
	template<> struct circular_adjacent_multiplet_impl<2> { using type = circular_adjacent_pair; };

	template<std::integral auto Arity> requires (Arity >= 0)
	using circular_adjacent_multiplet =
		typename circular_adjacent_multiplet_impl<static_cast<std::size_t>(Arity)>::type;

}
