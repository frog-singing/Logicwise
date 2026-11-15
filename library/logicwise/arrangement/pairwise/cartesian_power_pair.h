// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/arrangement/type.h>
#include <logicwise/index/type.h>
#include <logicwise/semantics/guard/safe_integer_cast.h>
#include <cstddef> //用于 std::size_t
#include <cassert> //用于 assert


//逻辑维度::细节
namespace logicwise::detail
{
	//排布::逐对 arrangement::pairwise================================================================================

	//笛卡尔幂对
	struct cartesian_power_pair : pairwise_arrangement_tag
	{
		static constexpr std::size_t arity{ 2 };

		using extent_type = Extent1D;
		using index_trait = IndexTrait2D;
		using index_type = typename index_trait::index_type;
		using index_integer_type = int;


	};

}
