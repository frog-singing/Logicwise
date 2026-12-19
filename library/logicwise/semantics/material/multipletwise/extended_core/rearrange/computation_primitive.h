// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <type_traits> //用于 std::remove_reference_t


//逻辑导向::细节
namespace logicwise::detail
{
	//语义::物料::逐多元组 semantics::material::multipletwise================================================================================

	template<typename MaterialAgent>
	struct rearrange_computation_primitive
	{
		using index_type = typename MaterialAgent::index_type;

		template<typename Invocable, index_type Index>
		static constexpr decltype(auto) invoke_at()
		{
			return std::remove_reference_t<Invocable>{}.template operator() <
				MaterialAgent::template local_view<Index>()
			> ();
		}
	};

}
