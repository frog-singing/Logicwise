// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/arrangement/type.h>
#include <logicwise/index/type.h>
#include <logicwise/semantics/guard/safe_integer_cast.h>
#include <cstddef> //用于 std::size_t
#include <cassert> //用于 assert


//逻辑导向::细节
namespace logicwise::detail
{
	//排布::逐对 arrangement::pairwise================================================================================

	//单向环状相邻对
	struct base_circular_adjacent_pair
	{
		static constexpr std::size_t arity{ 2 };

		using extent_type = Extent1D;
		using index_trait = IndexTrait2D;
		using index_type = typename index_trait::index_type;
		using index_integer_type = int;

		static constexpr std::size_t index_count(extent_type extent) noexcept
		{
			return extent.i();
		}

		static constexpr auto unrank(extent_type extent, std::size_t scalar_index) noexcept
		{
			assert(scalar_index < index_count(extent) && "[logicwise] Scalar index out of range.");

			std::size_t index_j{ scalar_index + 1 };

			return index_type
			{
				scalar_index,
				index_j == extent.i() ? 0 : index_j
			};
		}

		static constexpr bool valid_index(extent_type extent, index_type index) noexcept
		{
			const std::size_t extent_i{ extent.i() };
			const std::size_t index_i{ index[0] }, index_j{ index[1] };

			return index_i < extent_i && index_j < extent_i &&
				(
					index_i + 1 == index_j ||
					(index_i == extent_i - 1 && index_j == 0)
				);
		}

		struct forward_index_traverser
		{
			const index_integer_type extent_i;
			index_integer_type index_i{ 0 }, index_j;

			forward_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr forward_index_traverser(extent_type extent) noexcept
				: extent_i{ safe_integer_cast<index_integer_type>(extent.i()) }
				, index_j{ extent_i < 2 ? 0 : 1 }
			{}

			constexpr bool done() const noexcept { return index_i >= extent_i; }

			constexpr auto state() const noexcept
			{
				assert(!done() && index_i >= 0 && "[logicwise] Accessing illegal index.");

				return index_type
				{
					static_cast<std::size_t>(index_i),
					static_cast<std::size_t>(index_j)
				};
			}

			constexpr void step() noexcept
			{
				++index_i;
				++index_j;
				if (index_j >= extent_i) { index_j = 0; }
			}
		};

		struct reverse_index_traverser
		{
			index_integer_type index_i, index_j{ 0 };

			reverse_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr reverse_index_traverser(extent_type extent) noexcept
				: index_i{ safe_integer_cast<index_integer_type>(extent.i()) - 1 }
			{}

			constexpr bool done() const noexcept { return index_i < 0; }

			constexpr auto state() const noexcept
			{
				assert(!done() && "[logicwise] Accessing illegal index.");

				return index_type
				{
					static_cast<std::size_t>(index_i),
					static_cast<std::size_t>(index_j)
				};
			}

			constexpr void step() noexcept
			{
				index_j = index_i;
				--index_i;
			}
		};

		using fast_index_traverser = reverse_index_traverser;
		using light_index_traverser = reverse_index_traverser;

	};

	//[过渡用] [transitional]
	struct circular_adjacent_pair : base_circular_adjacent_pair, pairwise_arrangement_tag {};
	struct multipletwise_circular_adjacent_pair : base_circular_adjacent_pair, multipletwise_arrangement_tag {};

}
