// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/exosuit.h>
#include <logicwise/arrangement/type.h>
#include "constraint.h"
#include <cstddef> //用于 std::size_t


//逻辑导向::细节
namespace logicwise::detail
{
	//排布::代数 arrangement::algebra================================================================================

	//反转排布
	template<typename Arrangement>
	struct reversed_arrangement
	{
		using extent_type	= typename Arrangement::extent_type;
		using index_trait	= typename Arrangement::index_trait;
		using index_type	= typename Arrangement::index_type;

		static constexpr bool valid_extent(const extent_type& extent) noexcept
			requires ArrangementWithExtentValidator<Arrangement>
		{
			return Arrangement::valid_extent(extent);
		}

		template<extent_type Extent>
			requires ArrangementWithExtentValidator<Arrangement>
		static constexpr bool ValidExtent = Arrangement::template ValidExtent<Extent>;

		static constexpr std::size_t index_count(const extent_type& extent) noexcept
		{
			return Arrangement::index_count(extent);
		}

		static constexpr auto unrank(const extent_type& extent, std::size_t scalar_index) noexcept
			requires ArrangementWithUnranker<Arrangement>
		{
			return Arrangement::unrank(extent, index_count(extent) - 1 - scalar_index);
		}

		static constexpr bool valid_index(const extent_type& extent, const index_type& index) noexcept
			requires ArrangementWithIndexValidator<Arrangement>
		{
			return Arrangement::valid_index(extent, index);
		}

		static constexpr std::size_t rank(const extent_type& extent, const index_type& index) noexcept
			requires ArrangementWithRanker<Arrangement>
		{
			return index_count(extent) - 1 - Arrangement::rank(extent, index);
		}

		//正逆遍历器对调
		using forward_index_traverser	= typename Arrangement::reverse_index_traverser;
		using reverse_index_traverser	= typename Arrangement::forward_index_traverser;

		using fast_index_traverser		= typename Arrangement::fast_index_traverser;
		using light_index_traverser		= typename Arrangement::light_index_traverser;

	};

	//================================================================================

	template<typename Arrangement>
	struct elementwise_reversed_arrangement
		: reversed_arrangement<Arrangement>
		, elementwise_arrangement_tag
	{};

	template<typename Arrangement>
	struct multipletwise_reversed_arrangement
		: reversed_arrangement<Arrangement>
		, multipletwise_arrangement_tag
	{
		static constexpr std::size_t arity{ Arrangement::arity };
	};

	template<typename Arrangement>
	struct bipartite_reversed_arrangement
		: reversed_arrangement<Arrangement>
		, bipartite_arrangement_tag
	{
		static constexpr std::size_t arity{ 2 };
	};

	template<ArrangementWithPadding Arrangement>
	struct bipartite_reversed_arrangement<Arrangement>
		: reversed_arrangement<Arrangement>
		, bipartite_arrangement_tag
		, arrangement_with_padding_tag
	{
		static constexpr std::size_t arity{ 2 };
	};

	template<typename Arrangement>
	struct multipartite_reversed_arrangement
		: multipartite_arrangement_tag
		, uninstantiated_arrangement_tag
	{
		template<std::size_t Arity>
		struct arrangement
			: reversed_arrangement<typename Arrangement::template arrangement<Arity>>
			, multipartite_arrangement_tag
		{
			static constexpr std::size_t arity{ Arity };
		};
	};

	template<ArrangementWithPadding Arrangement>
	struct multipartite_reversed_arrangement<Arrangement>
		: multipartite_arrangement_tag
		, uninstantiated_arrangement_tag
		, arrangement_with_padding_tag
	{
		template<std::size_t Arity>
		struct arrangement
			: reversed_arrangement<typename Arrangement::template arrangement<Arity>>
			, multipartite_arrangement_tag
			, arrangement_with_padding_tag
		{
			static constexpr std::size_t arity{ Arity };
		};
	};

	//================================================================================

	template<typename Arrangement>
	struct reverse_arrangement_impl
	{
		static_assert(typewise::error_context<Arrangement>, "[logicwise] Invalid arrangement.");
	};

	// 1. 常规计算
	template<ElementwiseArrangement Arrangement>
	struct reverse_arrangement_impl<Arrangement>
	{
		using type = elementwise_reversed_arrangement<Arrangement>;
	};

	template<MultipletwiseArrangement Arrangement>
	struct reverse_arrangement_impl<Arrangement>
	{
		using type = multipletwise_reversed_arrangement<Arrangement>;
	};

	template<BipartiteArrangement Arrangement>
	struct reverse_arrangement_impl<Arrangement>
	{
		using type = bipartite_reversed_arrangement<Arrangement>;
	};

	template<UninstantiatedMultipartiteArrangement Arrangement>
	struct reverse_arrangement_impl<Arrangement>
	{
		using type = multipartite_reversed_arrangement<Arrangement>;
	};

	// 2. 消去双重反转（对合律）
	template<ElementwiseArrangement Arrangement>
	struct reverse_arrangement_impl<elementwise_reversed_arrangement<Arrangement>>
	{
		using type = Arrangement;
	};

	template<MultipletwiseArrangement Arrangement>
	struct reverse_arrangement_impl<multipletwise_reversed_arrangement<Arrangement>>
	{
		using type = Arrangement;
	};

	template<BipartiteArrangement Arrangement>
	struct reverse_arrangement_impl<bipartite_reversed_arrangement<Arrangement>>
	{
		using type = Arrangement;
	};

	template<UninstantiatedMultipartiteArrangement Arrangement>
	struct reverse_arrangement_impl<multipartite_reversed_arrangement<Arrangement>>
	{
		using type = Arrangement;
	};

	//================================================================================

	template<typename Arrangement>
	using reverse_arrangement = typename reverse_arrangement_impl<Arrangement>::type;

	//运算符 -arrangement 重载，按值传递来剥离 cvref
	template<Arrangement TargetArrangement>
	constexpr auto operator-(TargetArrangement) noexcept
	{
		return reverse_arrangement<TargetArrangement>{};
	}

}
