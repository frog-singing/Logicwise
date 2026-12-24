// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <concepts> //用于 std::same_as，C++20标准
#include <cstddef> //用于 std::size_t


//逻辑导向::细节
namespace logicwise::detail
{
	//排布::代数 arrangement::algebra================================================================================

	//带规模验证器排布约束
	template<typename Arrangement>
	concept ArrangementWithExtentValidator =
		requires(typename Arrangement::extent_type extent)
	{
		{ Arrangement::valid_extent(extent) } noexcept -> std::same_as<bool>;
	};

	//带索引计数器排布
	template<typename Arrangement>
	concept ArrangementWithIndexCounter =
		requires(typename Arrangement::extent_type extent)
	{
		{ Arrangement::index_count(extent) } noexcept -> std::same_as<std::size_t>;
	};

	//带反排名器排布
	template<typename Arrangement>
	concept ArrangementWithUnranker =
		requires(typename Arrangement::extent_type extent, std::size_t scalar_index)
	{
		{ Arrangement::unrank(extent, scalar_index) } noexcept -> std::same_as<typename Arrangement::index_type>;
	};

	//带索引验证器排布约束
	template<typename Arrangement>
	concept ArrangementWithIndexValidator =
		requires(typename Arrangement::extent_type extent, typename Arrangement::index_type index)
	{
		{ Arrangement::valid_index(extent, index) } noexcept -> std::same_as<bool>;
	};

	//带排名器排布
	template<typename Arrangement>
	concept ArrangementWithRanker =
		requires(typename Arrangement::extent_type extent, typename Arrangement::index_type index)
	{
		{ Arrangement::rank(extent, index) } noexcept -> std::same_as<std::size_t>;
	};

}
