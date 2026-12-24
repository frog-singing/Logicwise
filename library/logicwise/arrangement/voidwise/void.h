// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/arrangement/type.h>
#include <logicwise/index/type.h>
#include <cstddef> //用于 std::size_t
#include <cassert> //用于 assert


namespace logicwise::detail
{
	template<typename ExtentType, typename IndexTrait>
		requires (IndexTrait::index_extent == Extent1D{0})
	struct base_void;

	//struct multipletwise_void;
	struct multipartite_void;
	struct multipartite_void_padding;
}


//逻辑导向::细节
namespace logicwise::detail
{
	//排布::虚空维度 arrangement::voidwise================================================================================

	//基础虚空
	template<typename ExtentType, typename IndexTrait>
		requires (IndexTrait::index_extent == Extent1D{0})
	struct base_void
	{
		static constexpr std::size_t arity{ 0 };

		using extent_type = ExtentType;
		using index_trait = IndexTrait;
		using index_type = typename index_trait::index_type;

		static constexpr std::size_t index_count(const extent_type&) noexcept
		{
			return 0;
		}

		//不存在合法索引，不提供 unrank 方法

		static constexpr bool valid_index(const extent_type&, index_type) noexcept
		{
			return false;
		}

		//不存在合法索引，不提供 rank 方法

		struct default_index_traverser
		{
			default_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr default_index_traverser(const extent_type&) noexcept {}

			constexpr bool done() const noexcept { return true; }
			constexpr auto state() const noexcept
			{
				assert(false && "[logicwise] Accessing illegal index.");
				return index_type{};
			}
			constexpr void step() noexcept {}
		};

		using forward_index_traverser	= default_index_traverser;
		using reverse_index_traverser	= default_index_traverser;
		using fast_index_traverser		= default_index_traverser;
		using light_index_traverser		= default_index_traverser;

	};

	/*
	//逐多元组虚空
	struct multipletwise_void
		: base_void<Extent1D, IndexTrait0D>
		, multipletwise_arrangement_tag
	{};
	*/

	//多部虚空
	struct multipartite_void
		: base_void<Extent0D, IndexTrait0D>
		, multipartite_arrangement_tag
	{};

	//带填充多部虚空
	struct multipartite_void_padding
		: base_void<Extent0D, IndexTraitPadding0D>
		, multipartite_arrangement_tag
		, arrangement_with_padding_tag
	{};

}
