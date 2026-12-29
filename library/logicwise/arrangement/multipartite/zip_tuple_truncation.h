// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/arrangement/type.h>
#include <logicwise/index/type.h>
#include <logicwise/semantics/guard/safe_integer_cast.h>
#include <logicwise/arrangement/voidwise/void.h>
#include <logicwise/arrangement/elementwise/element.h>
#include <logicwise/arrangement/bipartite/zip_pair_truncation.h>
#include <cstddef> //用于 std::size_t
#include <cassert> //用于 assert


namespace logicwise::detail
{
	template<std::size_t Arity>
	struct zip_tuple_truncation_impl;

	struct zip_tuple_truncation;
}


//逻辑导向::细节
namespace logicwise::detail
{
	//排布::多部 arrangement::multipartite================================================================================

	//截断对齐多元组
	//主模板中 Arity 至少为 1
	template<std::size_t Arity>
	struct zip_tuple_truncation_impl : multipartite_arrangement_tag
	{
		using type = zip_tuple_truncation_impl;

		static constexpr std::size_t arity{ Arity };

		using extent_type = Extent<arity>;
		using index_trait = IndexTrait<arity>;
		using index_type = typename index_trait::index_type;
		using index_integer_type = int;

		static constexpr std::size_t index_count(const extent_type& extent) noexcept
		{
			return extent.min();
		}

		static constexpr auto unrank(const extent_type& extent, std::size_t scalar_index) noexcept
		{
			assert(scalar_index < index_count(extent) && "[logicwise] Scalar index out of range.");

			index_type index{};
			index.fill(scalar_index);
			return index;
		}

		static constexpr bool valid_index(const extent_type& extent, const index_type& index) noexcept
		{
			const std::size_t index_head{ index[0] };
			if (index_head >= index_count(extent)) { return false; }

			for (std::size_t i{ 1 }; i < arity; ++i)
			{
				if (index[i] != index_head) { return false; }
			}

			return true;
		}

		static constexpr std::size_t rank(const extent_type& extent, const index_type& index) noexcept
		{
			assert(valid_index(extent, index) && "[logicwise] Index out of bounds.");

			return index[0];
		}

		struct forward_index_traverser
		{
			const index_integer_type min_extent;
			index_integer_type uniform_index{ 0 };

			forward_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr forward_index_traverser(const extent_type& extent) noexcept
				: min_extent{ safe_integer_cast<index_integer_type>(index_count(extent)) }
			{}

			constexpr bool done() const noexcept { return uniform_index >= min_extent; }

			constexpr auto state() const noexcept
			{
				assert(!done() && uniform_index >= 0 && "[logicwise] Accessing illegal index.");

				index_type index{};
				index.fill(static_cast<std::size_t>(uniform_index));
				return index;
			}

			constexpr void step() noexcept { ++uniform_index; }
		};

		struct reverse_index_traverser
		{
			index_integer_type uniform_index;

			reverse_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr reverse_index_traverser(const extent_type& extent) noexcept
				: uniform_index{ safe_integer_cast<index_integer_type>(index_count(extent)) - 1 }
			{}

			constexpr bool done() const noexcept { return uniform_index < 0; }

			constexpr auto state() const noexcept
			{
				assert(!done() && "[logicwise] Accessing illegal index.");

				index_type index{};
				index.fill(static_cast<std::size_t>(uniform_index));
				return index;
			}

			constexpr void step() noexcept { --uniform_index; }
		};

		using fast_index_traverser = reverse_index_traverser;
		using light_index_traverser = reverse_index_traverser;

	};

	template<> struct zip_tuple_truncation_impl<0> { using type = multipartite_void; };
	template<> struct zip_tuple_truncation_impl<1> { using type = multipartite_element; };
	template<> struct zip_tuple_truncation_impl<2> { using type = multipartite_zip_pair_truncation; };

	struct zip_tuple_truncation
		: multipartite_arrangement_tag
		, uninstantiated_arrangement_tag
	{
		template<std::size_t Arity>
		using arrangement = zip_tuple_truncation_impl<Arity>::type;
	};

}
