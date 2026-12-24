// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/exosuit.h>
#include <logicwise/index/type.h>
#include <cstddef> //用于 std::size_t
#include <array> //用于 std::array
#include <cassert> //用于 assert


//逻辑导向::细节
namespace logicwise::detail
{
	//索引 index================================================================================

	//索引嵌入器主模板
	template<typename LocalIndexType, typename BaseIndexType, std::size_t Layer = 0>
	struct index_embedder
	{
		static_assert(typewise::error_context<LocalIndexType, BaseIndexType>,
			"[logicwise] Incompatible index types for embedding.");
	};

	//将局部索引 local_index 嵌入到基底索引 base_index 中
	template<typename LocalIndexType, typename BaseIndexType>
	constexpr auto embed_index(const LocalIndexType& local_index, const BaseIndexType& base_index) noexcept
	{
		return index_embedder<LocalIndexType, BaseIndexType>::embed(local_index, base_index);
	}

	//--------------------------------------------------------------------------------

	//特化 1（外层同态分配）：LocalDimension >= 2，依照 local_index 外层结构逐层全量展开
	template<DecomposableIndex LocalIndexType, Index BaseIndexType>
		requires (IndexTypeTrait<LocalIndexType>::index_extent.dimension >= 2)
	struct index_embedder<LocalIndexType, BaseIndexType, 0>
	{
		using LocalIndexTypeTrait = IndexTypeTrait<LocalIndexType>;
		static constexpr std::size_t Arity{ LocalIndexTypeTrait::index_extent.i() };

		using SubIndexEmbedder =
			index_embedder<typename LocalIndexTypeTrait::decomposed_index_type, BaseIndexType, 0>;

		using embedded_type = std::array<typename SubIndexEmbedder::embedded_type, Arity>;

		static constexpr embedded_type embed(const LocalIndexType& local_index, const BaseIndexType& base_index) noexcept
		{
			embedded_type embedded_index{};

			if constexpr (Arity > 0)
			{
				for (std::size_t i{ 0 }; i < Arity; ++i)
				{
					embedded_index[i] = SubIndexEmbedder::embed(local_index[i], base_index);
				}
			}

			return embedded_index;
		}
	};

	//特化 2（标量单层提取）：LocalDimension == 0，消耗 base_index 最外 1 层
	template<DecomposableIndex BaseIndexType>
	struct index_embedder<std::size_t, BaseIndexType, 0>
	{
		using BaseIndexTypeTrait = IndexTypeTrait<BaseIndexType>;
		using embedded_type = typename BaseIndexTypeTrait::decomposed_index_type;

		static constexpr embedded_type embed(std::size_t local_index, const BaseIndexType& base_index) noexcept
		{
			assert(local_index < BaseIndexTypeTrait::index_extent.i()
				&& "[logicwise] Scalar index out of range.");

			return base_index[local_index];
		}
	};

	//特化 3（分支路径步进下探）：LocalDimension == 1，按坐标分量逐层索引 base_index 中的子超长方体
	template<std::size_t BranchDepth, DecomposableIndex BaseIndexType, std::size_t Layer>
		requires (Layer < BranchDepth)
	struct index_embedder<std::array<std::size_t, BranchDepth>, BaseIndexType, Layer>
	{
		using LocalIndexType = std::array<std::size_t, BranchDepth>;
		using BaseIndexTypeTrait = IndexTypeTrait<BaseIndexType>;

		using NextLayerIndexEmbedder =
			index_embedder<LocalIndexType, typename BaseIndexTypeTrait::decomposed_index_type, Layer + 1>;

		using embedded_type = typename NextLayerIndexEmbedder::embedded_type;

		static constexpr embedded_type embed(const LocalIndexType& local_index, const BaseIndexType& base_index) noexcept
		{
			const std::size_t coordinate_component{ local_index[Layer] };

			assert(coordinate_component < BaseIndexTypeTrait::index_extent.i()
				&& "[logicwise] Coordinate component out of range.");

			return NextLayerIndexEmbedder::embed(local_index, base_index[coordinate_component]);
		}
	};

	//特化 4（分支路径终止）：LocalDimension == 1，Layer 到达 BranchDepth 时返回目标子树
	template<std::size_t BranchDepth, Index BaseIndexType>
	struct index_embedder<std::array<std::size_t, BranchDepth>, BaseIndexType, BranchDepth>
	{
		using LocalIndexType = std::array<std::size_t, BranchDepth>;
		using embedded_type = BaseIndexType;

		static constexpr embedded_type embed(const LocalIndexType&, const BaseIndexType& base_index) noexcept
		{
			return base_index;
		}
	};

}
