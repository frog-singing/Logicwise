// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/arrangement/type.h>
#include <logicwise/index/type.h>
#include <logicwise/semantics/guard/safe_integer_cast.h>
#include <logicwise/arrangement/arithmetic/power.h>
#include <logicwise/arrangement/nullwise/null.h>
#include <logicwise/arrangement/elementwise/element.h>
#include <logicwise/arrangement/pairwise/cartesian_power_pair.h>
#include <cstddef> //用于 std::size_t
#include <cassert> //用于 assert
#include <concepts> //用于 std::integral，C++20标准


//逻辑导向::细节
namespace logicwise::detail
{
	//排布::逐多元组 arrangement::multipletwise================================================================================

	//笛卡尔幂多元组
	//主模板中 Arity 至少为 1
	template<std::size_t Arity>
	struct cartesian_power_multiplet_impl : multipletwise_arrangement_tag
	{
		using type = cartesian_power_multiplet_impl;

		static constexpr std::size_t arity{ Arity };

		using extent_type = Extent1D;
		using index_trait = IndexTrait<arity>;
		using index_type = typename index_trait::index_type;
		using index_integer_type = int;

		static constexpr std::size_t index_count(extent_type extent) noexcept
		{
			return power(extent.i(), arity);
		}

		static constexpr auto unrank(extent_type extent, std::size_t scalar_index) noexcept
		{
			assert(scalar_index < index_count(extent) && "[logicwise] Scalar index out of range.");

			const std::size_t extent_i{ extent.i() };
			index_type index{};
			std::size_t remaining_index_count{ scalar_index };

			for (std::size_t i{ arity }; i > 0;)
			{
				--i;
				index[i] = remaining_index_count % extent_i;
				remaining_index_count /= extent_i;
			}

			return index;
		}

		static constexpr bool valid_index(extent_type extent, const index_type& index) noexcept
		{
			const std::size_t extent_i{ extent.i() };

			for (std::size_t i{ 0 }; i < arity; ++i)
			{
				if (index[i] >= extent_i) { return false; }
			}

			return true;
		}

		static constexpr std::size_t rank(extent_type extent, const index_type& index) noexcept
		{
			assert(valid_index(extent, index) && "[logicwise] Index out of bounds.");

			const std::size_t extent_i{ extent.i() };
			std::size_t scalar_index{ index[0] };

			for (std::size_t i{ 1 }; i < arity; ++i)
			{
				scalar_index = scalar_index * extent_i + index[i];
			}

			return scalar_index;
		}

		struct forward_index_traverser
		{
			const index_integer_type max_index;
			index_integer_type index_head{ 0 };
			index_type index{};

			forward_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr forward_index_traverser(extent_type extent) noexcept
				: max_index{ safe_integer_cast<index_integer_type>(extent.i()) - 1 }
			{}

			constexpr bool done() const noexcept { return index_head > max_index; }

			constexpr const index_type& state() const noexcept
			{
				assert(!done() && index_head >= 0 && "[logicwise] Accessing illegal index.");

				return index;
			}

			constexpr void step() noexcept // requires (arity >= 1)
			{
				const std::size_t unsigned_max_index{ static_cast<std::size_t>(max_index) };
				std::size_t position{ arity - 1 };

				while (position > 0 && index[position] == unsigned_max_index)
				{
					index[position] = 0;
					--position;
				}

				++index[position];

				if (position == 0) { ++index_head; }
			}
		};

		struct reverse_index_traverser
		{
			const std::size_t max_index;
			index_integer_type index_head;
			index_type index{};

			reverse_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr reverse_index_traverser(extent_type extent) noexcept
				: max_index{ extent.i() - 1 }
				, index_head{ safe_integer_cast<index_integer_type>(extent.i()) - 1 }
			{
				index.fill(max_index);
			}

			constexpr bool done() const noexcept { return index_head < 0; }

			constexpr const index_type& state() const noexcept
			{
				assert(!done() && "[logicwise] Accessing illegal index.");

				return index;
			}

			constexpr void step() noexcept // requires (arity >= 1)
			{
				std::size_t position{ arity - 1 };

				while (position > 0 && index[position] == 0)
				{
					index[position] = max_index;
					--position;
				}

				--index[position];

				if (position == 0) { --index_head; }
			}
		};

		using fast_index_traverser = forward_index_traverser;
		using light_index_traverser = forward_index_traverser;

	};

	template<> struct cartesian_power_multiplet_impl<0> { using type = multipletwise_null<0>; };
	template<> struct cartesian_power_multiplet_impl<1> { using type = multipletwise_element; };
	template<> struct cartesian_power_multiplet_impl<2> { using type = cartesian_power_pair; };

	template<std::integral auto Arity> requires (Arity >= 0)
		using cartesian_power_multiplet =
		typename cartesian_power_multiplet_impl<static_cast<std::size_t>(Arity)>::type;

}
