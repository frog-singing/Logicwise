// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include "valid_extent.h"
#include <cstddef> //用于 std::size_t
#include <variant> //用于 std::monostate


//逻辑导向::细节
namespace logicwise::detail
{
	//索引 index================================================================================

	template<typename Arrangement, auto Extent>
	concept TraversableExtent =
		ValidExtent<Arrangement, Extent> &&
		!(typename Arrangement::light_index_traverser{ Extent }.done());

	//需要满足 TraversableExtent<Arrangement, Extent>
	//state() 的返回类型可能是 index_type 或 const index_type&，此处 probe_index 必须进行值拷贝，即 auto，而非 decltype(auto)
	template<typename Arrangement, auto Extent,
		typename IndexTraverserType = typename Arrangement::light_index_traverser>
	inline constexpr auto probe_index
	{
		IndexTraverserType{ Extent }.state()
	};

	template<typename Arrangement, auto Extent,
		typename IndexTraverserType = typename Arrangement::light_index_traverser>
	struct arrangement_extent_trait
	{
		static constexpr bool traversable{ TraversableExtent<Arrangement, Extent> };

		static constexpr auto probe_index = []{

			if constexpr (traversable)
			{
				return detail::probe_index<Arrangement, Extent, IndexTraverserType>;
			}
			else
			{
				return std::monostate{};
			}
		}();

		static constexpr std::size_t index_count() noexcept
		{
			return Arrangement::index_count(Extent);
		}
	};

	template<auto Data>
	struct view_extent_trait
	{
		static constexpr bool traversable{ Data.size > 0 };

		static constexpr auto probe_index = []{

			if constexpr (traversable)
			{
				return Data[0];
			}
			else
			{
				return std::monostate{};
			}
		}();

		static constexpr std::size_t index_count() noexcept
		{
			return Data.size;
		}
	};

}
