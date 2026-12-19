// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <cstddef> //用于 std::size_t
#include <type_traits> //用于 std::remove_cvref_t (C++20)
#include <array> //用于 std::array
#include <cassert> //用于 assert


//逻辑导向::细节
namespace logicwise::detail
{
	//索引 index================================================================================

	//重映射索引：将局部索引 local_index 映射到基底索引 base_index 中
	template<typename LocalIndexType, typename BaseIndexType>
	constexpr auto remap_index(const LocalIndexType& local_index, const BaseIndexType& base_index) noexcept
	{
		constexpr auto LocalExtent{ IndexTypeTrait<LocalIndexType>::index_extent };
		constexpr auto BaseExtent{ IndexTypeTrait<BaseIndexType>::index_extent };

		static_assert(BaseExtent.dimension >= 1,
			"[logicwise] Base index for remapping cannot be scalar.");

		if constexpr (LocalExtent.dimension == 0)
		{
			//递归基（0D 标量）：直接单点查表
			assert(local_index < BaseExtent.i() && "[logicwise] Local index out of range.");
			return base_index[local_index];
		}
		else
		{
			//递归步（1D 及以上）：沿外层第一维展开，逐分量递归重映射
			constexpr std::size_t Arity{ LocalExtent.i() };
			using MappedElementType = std::remove_cvref_t<decltype(remap_index(local_index[0], base_index))>;

			std::array<MappedElementType, Arity> result{};

			for (std::size_t i{ 0 }; i < Arity; ++i)
			{
				result[i] = remap_index(local_index[i], base_index);
			}

			return result;
		}
	}

}
