// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/arrangement/type.h>
#include <logicwise/index/type.h>
#include <logicwise/semantics/guard/safe_integer_cast.h>
#include <cstddef> //用于 std::size_t
#include <algorithm> //用于 std::max
#include <cassert> //用于 assert


namespace logicwise::detail
{
	struct base_zip_pair_padding;

	struct zip_pair_padding;
	struct multipartite_zip_pair_padding;
}


//逻辑导向::细节
namespace logicwise::detail
{
	//排布::二部 arrangement::bipartite================================================================================

	//基础填充对齐对
	struct base_zip_pair_padding : arrangement_with_padding_tag
	{
		static constexpr std::size_t arity{ 2 };

		using extent_type = Extent2D;
		using index_trait = IndexTraitPadding2D;
		using index_type = typename index_trait::index_type;
		using index_integer_type = int;

		static constexpr std::size_t index_count(extent_type extent) noexcept
		{
			return (std::max)(extent.i(), extent.j());
		}

		static constexpr auto unrank(extent_type extent, std::size_t scalar_index) noexcept
		{
			assert(scalar_index < index_count(extent) && "[logicwise] Scalar index out of range.");

			return index_type
			{
				{
					scalar_index,
					scalar_index
				},
				{
					scalar_index >= extent.i(),
					scalar_index >= extent.j()
				}
			};
		}

		//虚拟排布不需要提供 valid_index 和 rank 方法

		struct forward_index_traverser
		{
			const index_integer_type extent_i, extent_j, max_extent;
			index_integer_type uniform_index{ 0 };

			forward_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr forward_index_traverser(extent_type extent) noexcept
				: extent_i{ safe_integer_cast<index_integer_type>(extent.i()) }
				, extent_j{ safe_integer_cast<index_integer_type>(extent.j()) }
				, max_extent{ (std::max)(extent_i, extent_j) }
			{}

			constexpr bool done() const noexcept { return uniform_index >= max_extent; }

			constexpr auto state() const noexcept
			{
				assert(!done() && uniform_index >= 0 && "[logicwise] Accessing illegal index.");

				return index_type
				{
					{
						static_cast<std::size_t>(uniform_index),
						static_cast<std::size_t>(uniform_index)
					},
					{
						uniform_index >= extent_i,
						uniform_index >= extent_j
					}
				};
			}

			constexpr void step() noexcept { ++uniform_index; }
		};

		struct reverse_index_traverser
		{
			const index_integer_type extent_i, extent_j;
			index_integer_type uniform_index;

			reverse_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr reverse_index_traverser(extent_type extent) noexcept
				: extent_i{ safe_integer_cast<index_integer_type>(extent.i()) }
				, extent_j{ safe_integer_cast<index_integer_type>(extent.j()) }
				, uniform_index{ (std::max)(extent_i, extent_j) - 1 }
			{}

			constexpr bool done() const noexcept { return uniform_index < 0; }

			constexpr auto state() const noexcept
			{
				assert(!done() && "[logicwise] Accessing illegal index.");

				return index_type
				{
					{
						static_cast<std::size_t>(uniform_index),
						static_cast<std::size_t>(uniform_index)
					},
					{
						uniform_index >= extent_i,
						uniform_index >= extent_j
					}
				};
			}

			constexpr void step() noexcept { --uniform_index; }
		};

		using fast_index_traverser = reverse_index_traverser;
		using light_index_traverser = reverse_index_traverser;

	};

	//二部填充对齐对
	struct zip_pair_padding : base_zip_pair_padding, bipartite_arrangement_tag {};

	//多部填充对齐对
	struct multipartite_zip_pair_padding : base_zip_pair_padding, multipartite_arrangement_tag {};

}
