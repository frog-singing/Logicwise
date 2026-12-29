// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/arrangement/type.h>
#include <logicwise/index/type.h>
#include <logicwise/semantics/guard/safe_integer_cast.h>
#include <cstddef> //用于 std::size_t
#include <cassert> //用于 assert


namespace logicwise::detail
{
	struct base_cartesian_product_pair;

	struct cartesian_product_pair;
	struct multipartite_cartesian_product_pair;
}


//逻辑导向::细节
namespace logicwise::detail
{
	//排布::二部 arrangement::bipartite================================================================================

	//基础笛卡尔积对
	struct base_cartesian_product_pair
	{
		static constexpr std::size_t arity{ 2 };

		using extent_type = Extent2D;
		using index_trait = IndexTrait2D;
		using index_type = typename index_trait::index_type;
		using index_integer_type = int;

		static constexpr std::size_t index_count(extent_type extent) noexcept
		{
			return extent.i() * extent.j();
		}

		static constexpr auto unrank(extent_type extent, std::size_t scalar_index) noexcept
		{
			assert(scalar_index < index_count(extent) && "[logicwise] Scalar index out of range.");

			const std::size_t extent_j{ extent.j() };

			return index_type
			{
				scalar_index / extent_j,
				scalar_index % extent_j
			};
		}

		static constexpr bool valid_index(extent_type extent, index_type index) noexcept
		{
			return index[0] < extent.i() && index[1] < extent.j();
		}

		static constexpr std::size_t rank(extent_type extent, index_type index) noexcept
		{
			assert(valid_index(extent, index) && "[logicwise] Index out of bounds.");

			return index[0] * extent.j() + index[1];
		}

		struct forward_index_traverser
		{
			const index_integer_type extent_j, extent_i;
			index_integer_type index_i{ 0 }, index_j{ 0 };

			forward_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr forward_index_traverser(extent_type extent) noexcept
				: extent_j{ safe_integer_cast<index_integer_type>(extent.j()) }
				, extent_i{ extent_j <= 0 ? 0 : safe_integer_cast<index_integer_type>(extent.i()) }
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
				++index_j;

				if (index_j >= extent_j)
				{
					++index_i;
					index_j = 0;
				}
			}
		};

		struct reverse_index_traverser
		{
			const index_integer_type max_index_j;
			index_integer_type index_i, index_j;

			reverse_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr reverse_index_traverser(extent_type extent) noexcept
				: max_index_j{ safe_integer_cast<index_integer_type>(extent.j()) - 1 }
				, index_i{ max_index_j < 0 ? -1 : safe_integer_cast<index_integer_type>(extent.i()) - 1 }
				, index_j{ max_index_j }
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
				--index_j;

				if (index_j < 0)
				{
					--index_i;
					index_j = max_index_j;
				}
			}
		};

		using fast_index_traverser = reverse_index_traverser;
		using light_index_traverser = reverse_index_traverser;

	};

	//二部笛卡尔积对
	struct cartesian_product_pair : base_cartesian_product_pair, bipartite_arrangement_tag {};

	//多部笛卡尔积对
	struct multipartite_cartesian_product_pair : base_cartesian_product_pair, multipartite_arrangement_tag {};

}
