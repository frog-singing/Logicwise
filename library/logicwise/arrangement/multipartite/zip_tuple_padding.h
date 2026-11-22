// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/arrangement/type.h>
#include <logicwise/index/type.h>
#include <logicwise/semantics/guard/safe_integer_cast.h>
#include <logicwise/arrangement/voidwise/void.h>
#include <logicwise/arrangement/elementwise/element.h>
#include <logicwise/arrangement/bipartite/zip_pair_padding.h>
#include <cstddef> //用于 std::size_t
#include <algorithm> //用于 std::min, std::max
#include <cassert> //用于 assert
#include <array> //用于 std::array


namespace logicwise::detail
{
	template<std::size_t Arity>
	struct zip_tuple_padding_impl;

	struct zip_tuple_padding;
}


//逻辑维度::细节
namespace logicwise::detail
{
	//排布::多部 arrangement::multipartite================================================================================

	//填充对齐多元组
	//主模板中 Arity 至少为 1
	template<std::size_t Arity>
	struct zip_tuple_padding_impl : multipartite_arrangement_tag, arrangement_with_padding_tag
	{
		using type = zip_tuple_padding_impl;

		static constexpr std::size_t arity{ Arity };

		using extent_type = Extent<arity>;
		using index_trait = IndexTraitPadding<arity>;
		using index_type = typename index_trait::index_type;
		using index_integer_type = int;

		static constexpr std::size_t index_count(const extent_type& extent) noexcept
		{
			std::size_t count{ extent.i() };

			for (std::size_t i{ 1 }; i < arity; ++i)
			{
				count = (std::max)(count, extent[i]);
			}

			return count;
		}

		static constexpr auto unrank(const extent_type& extent, std::size_t scalar_index) noexcept
		{
			assert(scalar_index < index_count(extent) && "[logicwise] Scalar index out of range.");

			index_type index{};
			index.component.fill(scalar_index);
			auto& should_pad{ index.should_pad };

			for (std::size_t i{ 0 }; i < arity; ++i)
			{
				should_pad[i] = scalar_index >= extent[i];
			}

			return index;
		}

		//虚拟排布不提供 valid_index 方法

		struct forward_index_traverser
		{
			std::array<index_integer_type, arity> extent{}; //const
			index_integer_type min_extent{}, max_extent{}; //const
			index_integer_type uniform_index{ 0 };

			forward_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr forward_index_traverser(const extent_type& extent) noexcept
			{
				for (std::size_t i{ 0 }; i < arity; ++i)
				{
					this->extent[i] = safe_integer_cast<index_integer_type>(extent[i]);
				}

				min_extent = this->extent[0];
				max_extent = this->extent[0];

				for (std::size_t i{ 1 }; i < arity; ++i)
				{
					min_extent = (std::min)(min_extent, this->extent[i]);
					max_extent = (std::max)(max_extent, this->extent[i]);
				}
			}

			constexpr bool done() const noexcept { return uniform_index >= max_extent; }

			constexpr auto state() const noexcept
			{
				assert(!done() && uniform_index >= 0 && "[logicwise] Accessing illegal index.");

				index_type index{};
				index.component.fill(static_cast<std::size_t>(uniform_index));
				
				// index.should_pad 默认初始化为全 false
				if (uniform_index < min_extent) { return index; }

				auto& should_pad{ index.should_pad };

				for (std::size_t i{ 0 }; i < arity; ++i)
				{
					should_pad[i] = uniform_index >= extent[i];
				}

				return index;
			}

			constexpr void step() noexcept { ++uniform_index; }
		};

		struct reverse_index_traverser
		{
			std::array<index_integer_type, arity> extent{}; //const
			index_integer_type min_extent{}; //const
			index_integer_type uniform_index{};

			reverse_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr reverse_index_traverser(const extent_type& extent) noexcept
			{
				for (std::size_t i{ 0 }; i < arity; ++i)
				{
					this->extent[i] = safe_integer_cast<index_integer_type>(extent[i]);
				}

				min_extent = this->extent[0];
				uniform_index = this->extent[0];

				for (std::size_t i{ 1 }; i < arity; ++i)
				{
					min_extent = (std::min)(min_extent, this->extent[i]);
					uniform_index = (std::max)(uniform_index, this->extent[i]);
				}

				--uniform_index;
			}

			constexpr bool done() const noexcept { return uniform_index < 0; }

			constexpr auto state() const noexcept
			{
				assert(!done() && "[logicwise] Accessing illegal index.");

				index_type index{};
				index.component.fill(static_cast<std::size_t>(uniform_index));

				// index.should_pad 默认初始化为全 false
				if (uniform_index < min_extent) { return index; }

				auto& should_pad{ index.should_pad };

				for (std::size_t i{ 0 }; i < arity; ++i)
				{
					should_pad[i] = uniform_index >= extent[i];
				}

				return index;
			}

			constexpr void step() noexcept { --uniform_index; }
		};

		using fast_index_traverser = reverse_index_traverser;
		using light_index_traverser = reverse_index_traverser;

	};

	template<> struct zip_tuple_padding_impl<0> { using type = multipartite_void_padding; };
	template<> struct zip_tuple_padding_impl<1> { using type = multipartite_element_padding; };
	template<> struct zip_tuple_padding_impl<2> { using type = multipartite_zip_pair_padding; };

	struct zip_tuple_padding : multipartite_arrangement_tag, arrangement_with_padding_tag
	{
		template<std::size_t Arity>
		using arrangement = zip_tuple_padding_impl<Arity>::type;
	};

}
