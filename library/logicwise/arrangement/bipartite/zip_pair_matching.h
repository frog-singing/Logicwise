// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/arrangement/type.h>
#include <logicwise/index/type.h>
#include <logicwise/semantics/guard/extent_component_mismatch.h>
#include <logicwise/semantics/guard/safe_integer_cast.h>
#include <cstddef> //用于 std::size_t
#include <algorithm> //用于 std::min
#include <cassert> //用于 assert


namespace logicwise::detail
{
	struct base_zip_pair_matching;

	struct zip_pair_matching;
	struct multipartite_zip_pair_matching;
}


//逻辑维度::细节
namespace logicwise::detail
{
	//排布::二部 arrangement::bipartite================================================================================

	//基础匹配对齐对
	struct base_zip_pair_matching
	{
		static constexpr std::size_t arity{ 2 };

		using extent_type = Extent2D;
		using index_trait = IndexTrait2D;
		using index_type = typename index_trait::index_type;
		using index_integer_type = int;

		template<extent_type Extent>
		static constexpr bool ValidExtent = []{
			static_assert(Extent.i() == Extent.j(), "[logicwise] Extent component mismatch.");
			return true;
		}();

		static constexpr bool valid_extent(extent_type extent) noexcept
		{
			return extent.i() == extent.j();
		}

		static constexpr void verify_extent(extent_type extent) noexcept
		{
			if (!valid_extent(extent)) [[unlikely]] { extent_component_mismatch(); }
		}

		static constexpr std::size_t index_count(extent_type extent) noexcept
		{
			verify_extent(extent);
			return extent.i();
		}

		static constexpr auto unrank(extent_type extent, std::size_t scalar_index) noexcept
		{
			assert(valid_extent(extent) && "[logicwise] Extent component mismatch.");
			assert(scalar_index < index_count(extent) && "[logicwise] Scalar index out of range.");

			return index_type
			{
				scalar_index,
				scalar_index
			};
		}

		static constexpr bool valid_index(extent_type extent, index_type index) noexcept
		{
			assert(valid_extent(extent) && "[logicwise] Extent component mismatch.");

			std::size_t index_i{ index[0] }, index_j{ index[1] };
			return index_i < extent.i() && index_i == index_j;
		}

		struct forward_index_traverser
		{
			const index_integer_type uniform_extent;
			index_integer_type uniform_index{ 0 };

			forward_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr forward_index_traverser(extent_type extent) noexcept
				: uniform_extent{ safe_integer_cast<index_integer_type>(extent.i()) }
			{
				verify_extent(extent);
			}

			constexpr bool done() const noexcept { return uniform_index >= uniform_extent; }

			constexpr auto state() const noexcept
			{
				assert(!done() && uniform_index >= 0 && "[logicwise] Accessing illegal index.");

				return index_type
				{
					static_cast<std::size_t>(uniform_index),
					static_cast<std::size_t>(uniform_index)
				};
			}

			constexpr void step() noexcept { ++uniform_index; }
		};

		struct reverse_index_traverser
		{
			index_integer_type uniform_index;

			reverse_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr reverse_index_traverser(extent_type extent) noexcept
				: uniform_index{ safe_integer_cast<index_integer_type>(extent.i()) - 1 }
			{
				verify_extent(extent);
			}

			constexpr bool done() const noexcept { return uniform_index < 0; }

			constexpr auto state() const noexcept
			{
				assert(!done() && "[logicwise] Accessing illegal index.");

				return index_type
				{
					static_cast<std::size_t>(uniform_index),
					static_cast<std::size_t>(uniform_index)
				};
			}

			constexpr void step() noexcept { --uniform_index; }
		};

		using fast_index_traverser = reverse_index_traverser;
		using light_index_traverser = reverse_index_traverser;

	};

	//二部匹配对齐对
	struct zip_pair_matching : base_zip_pair_matching, bipartite_arrangement_tag {};

	//多部匹配对齐对
	struct multipartite_zip_pair_matching : base_zip_pair_matching, multipartite_arrangement_tag {};

}
