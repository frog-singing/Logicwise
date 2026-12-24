// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/exosuit.h>
#include <logicwise/arrangement/type.h>
#include <logicwise/index/type.h>
#include <logicwise/semantics/guard/safe_integer_cast.h>
#include <cstddef> //用于 std::size_t
#include <cassert> //用于 assert


namespace logicwise::detail
{
	template<std::size_t Dimension, typename ExtentType, typename IndexTrait>
		requires (IndexTrait::index_extent == Extent1D{0})
	struct base_null;

	template<std::size_t Dimension>
		requires (Dimension <= 1)
	struct multipletwise_null;

	struct multipartite_null;
	//struct multipartite_null_padding;
}


//逻辑导向::细节
namespace logicwise::detail
{
	//排布::空元维度 arrangement::nullwise================================================================================

	template<std::size_t Dimension, typename ExtentType, typename IndexTrait>
		requires (IndexTrait::index_extent == Extent1D{0})
	struct base_null
	{
		static_assert(Dimension <= ExtentType::dimension, "[logicwise] Incompatible dimensions.");
		static_assert(typewise::error_context<base_null>, "[logicwise] Unsupported base_null specialization.");
	};

	//0维基础空元
	template<typename ExtentType, typename IndexTrait>
	struct base_null<0, ExtentType, IndexTrait>
	{
		static constexpr std::size_t arity{ 0 };

		using extent_type = ExtentType;
		using index_trait = IndexTrait;
		using index_type = typename index_trait::index_type;

		static constexpr std::size_t index_count(const extent_type&) noexcept
		{
			return 1;
		}

		static constexpr auto unrank(const extent_type&, std::size_t scalar_index) noexcept
		{
			assert(scalar_index == 0 && "[logicwise] Scalar index out of range.");

			return index_type{};
		}

		static constexpr bool valid_index(const extent_type&, index_type) noexcept
		{
			return true;
		}

		static constexpr std::size_t rank(const extent_type&, index_type) noexcept
		{
			return 0;
		}

		struct default_index_traverser
		{
			bool is_done{ false };

			default_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr default_index_traverser(const extent_type&) noexcept {}

			constexpr bool done() const noexcept { return is_done; }
			constexpr auto state() const noexcept
			{
				assert(!is_done && "[logicwise] Accessing illegal index.");
				return index_type{};
			}
			constexpr void step() noexcept { is_done = true; }
		};

		using forward_index_traverser	= default_index_traverser;
		using reverse_index_traverser	= default_index_traverser;
		using fast_index_traverser		= default_index_traverser;
		using light_index_traverser		= default_index_traverser;

	};

	//1维基础空元
	template<typename ExtentType, typename IndexTrait>
		requires (ExtentType::dimension >= 1)
	struct base_null<1, ExtentType, IndexTrait>
	{
		static constexpr std::size_t arity{ 0 };

		using extent_type = ExtentType;
		using index_trait = IndexTrait;
		using index_type = typename index_trait::index_type;
		using index_integer_type = int;

		static constexpr std::size_t index_count(const extent_type& extent) noexcept
		{
			return extent.i();
		}

		static constexpr auto unrank(const extent_type& extent, std::size_t scalar_index) noexcept
		{
			assert(scalar_index < index_count(extent) && "[logicwise] Scalar index out of range.");

			return index_type{};
		}

		static constexpr bool valid_index(const extent_type& extent, index_type) noexcept
		{
			return extent.i() > 0;
		}

		//存在重复索引，不提供 rank 方法

		struct default_index_traverser
		{
			index_integer_type coordinate_i;

			default_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr default_index_traverser(const extent_type& extent) noexcept
				: coordinate_i{ safe_integer_cast<index_integer_type>(extent.i()) - 1 }
			{}

			constexpr bool done() const noexcept { return coordinate_i < 0; }

			constexpr auto state() const noexcept
			{
				assert(!done() && "[logicwise] Accessing illegal index.");

				return index_type{};
			}

			constexpr void step() noexcept { --coordinate_i; }
		};

		using forward_index_traverser	= default_index_traverser;
		using reverse_index_traverser	= default_index_traverser;
		using fast_index_traverser		= default_index_traverser;
		using light_index_traverser		= default_index_traverser;

	};

	//逐多元组空元
	template<std::size_t Dimension>
		requires (Dimension <= 1)
	struct multipletwise_null
		: base_null<Dimension, Extent1D, IndexTrait0D>
		, multipletwise_arrangement_tag
	{};

	//多部空元
	struct multipartite_null
		: base_null<0, Extent0D, IndexTrait0D>
		, multipartite_arrangement_tag
	{};

	/*
	//带填充多部空元
	struct multipartite_null_padding
		: base_null<0, Extent0D, IndexTraitPadding0D>
		, multipartite_arrangement_tag
		, arrangement_with_padding_tag
	{};
	*/

}
