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
	//排布::逐元素 arrangement::elementwise================================================================================

	//回文序列元素
	// 0, 1, ..., N-2, N-1, N-2, ..., 1, 0（总计 2N - 1 个元素）
	struct palindrome_element : elementwise_arrangement_tag
	{
		using extent_type = Extent1D;
		using index_trait = IndexTraitScalar;
		using index_type = typename index_trait::index_type;
		using index_integer_type = int;

		static constexpr std::size_t index_count(extent_type extent) noexcept
		{
			const std::size_t extent_i{ extent.i() };
			return (extent_i == 0) ? 0 : (2 * extent_i - 1);
		}

		static constexpr index_type unrank(extent_type extent, std::size_t scalar_index) noexcept
		{
			assert(scalar_index < index_count(extent) && "[logicwise] Scalar index out of range.");

			const std::size_t extent_i{ extent.i() };
			return (scalar_index < extent_i) ? scalar_index : (2 * extent_i - 2 - scalar_index);
		}

		static constexpr bool valid_index(extent_type extent, index_type index) noexcept
		{
			return index < extent.i();
		}

		//存在重复索引，不提供 rank 方法

		struct forward_index_traverser
		{
			const index_integer_type extent_i;
			index_integer_type remaining_index_count;
			index_type index{ 0 };

			forward_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr forward_index_traverser(extent_type extent) noexcept
				: extent_i{ safe_integer_cast<index_integer_type>(extent.i()) }
				, remaining_index_count{ safe_integer_cast<index_integer_type>(index_count(extent)) - 1 }
			{}

			constexpr bool done() const noexcept { return remaining_index_count < 0; }

			constexpr index_type state() const noexcept
			{
				assert(!done() && "[logicwise] Accessing illegal index.");

				return index;
			}

			constexpr void step() noexcept
			{
				if (remaining_index_count >= extent_i) { ++index; }
				else { --index; }

				--remaining_index_count;
			}
		};

		//回文序列满足对称性，逆向序列与正向序列相同
		using reverse_index_traverser = forward_index_traverser;

		using fast_index_traverser = forward_index_traverser;
		using light_index_traverser = forward_index_traverser;

	};

}
