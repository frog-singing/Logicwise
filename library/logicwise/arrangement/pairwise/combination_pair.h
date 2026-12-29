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

	//组合对
	struct combination_pair : multipletwise_arrangement_tag
	{
		static constexpr std::size_t arity{ 2 };

		using extent_type = Extent1D;
		using index_trait = IndexTrait2D;
		using index_type = typename index_trait::index_type;
		using index_integer_type = int;

		static constexpr std::size_t index_count(extent_type extent) noexcept
		{
			const std::size_t extent_i{ extent.i() };
			return extent_i < 2 ? 0 : extent_i * (extent_i - 1) / 2;
		}

		static constexpr auto unrank(extent_type extent, std::size_t scalar_index) noexcept
		{
			assert(scalar_index < index_count(extent) && "[logicwise] Scalar index out of range.");

			const std::size_t extent_i{ extent.i() };

			// index_i 属于左闭右开区间 [low, high)
			std::size_t index_i{};
			std::size_t low{ 0 };
			std::size_t high{ extent_i - 1 }; // extent_i - 1 > 0 即 high > low

			std::size_t row_start_scalar_index{};

			while (low < high)
			{
				std::size_t middle{ low + (high - low) / 2 }; //向下取整
				std::size_t min_scalar_index{ middle * (2 * extent_i - middle - 1) / 2 };

				if (min_scalar_index > scalar_index)
				{
					high = middle;
				}
				else
				{
					index_i = middle;
					row_start_scalar_index = min_scalar_index;
					low = middle + 1;
				}
			}

			std::size_t index_j{ scalar_index - row_start_scalar_index + index_i + 1 };

			return index_type{ index_i, index_j };
		}

		static constexpr bool valid_index(extent_type extent, index_type index) noexcept
		{
			const std::size_t index_i{ index[0] }, index_j{ index[1] };

			return index_j < extent.i() &&
				index_i < index_j;
		}

		static constexpr std::size_t rank(extent_type extent, index_type index) noexcept
		{
			assert(valid_index(extent, index) && "[logicwise] Index out of bounds.");

			const std::size_t index_i{ index[0] }, index_j{ index[1] };
			std::size_t row_start_scalar_index{ index_i * (2 * extent.i() - index_i - 1) / 2 };
			return row_start_scalar_index + index_j - index_i - 1;
		}

		struct forward_index_traverser
		{
			const index_integer_type extent_i;
			index_integer_type index_i{ 0 }, index_j{ 1 };

			forward_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr forward_index_traverser(extent_type extent) noexcept
				: extent_i{ safe_integer_cast<index_integer_type>(extent.i()) }
			{}

			constexpr bool done() const noexcept { return index_j >= extent_i; }

			constexpr auto state() const noexcept
			{
				assert(!done() && index_j >= 0 && "[logicwise] Accessing illegal index.");

				return index_type
				{
					static_cast<std::size_t>(index_i),
					static_cast<std::size_t>(index_j)
				};
			}

			constexpr void step() noexcept
			{
				++index_j;

				//不要用 index_j >= extent_i，否则处于非法索引时连续 step 会导致无效开销
				if (index_j == extent_i)
				{
					++index_i;
					index_j = index_i + 1;
				}
			}
		};

		struct reverse_index_traverser
		{
			const index_integer_type max_index;
			index_integer_type index_i, index_j;

			reverse_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr reverse_index_traverser(extent_type extent) noexcept
				: max_index{ safe_integer_cast<index_integer_type>(extent.i()) - 1 }
				, index_i{ max_index - 1 }
				, index_j{ max_index }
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

				if (index_j <= index_i)
				{
					--index_i;
					index_j = max_index;
				}
			}
		};

		using fast_index_traverser = reverse_index_traverser;
		using light_index_traverser = forward_index_traverser;

	};

}
