// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/exosuit.h>
#include <logicwise/arrangement/type.h>
#include <type_traits> //用于 std::remove_reference_t, std::remove_cvref_t (C++20)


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

	template<typename TargetArrangement>
	struct rearrange_arranger_evaluator
	{
		using RawArrangement = std::remove_cvref_t<TargetArrangement>;

		static_assert(Arrangement<RawArrangement> && InstantiatedArrangement<RawArrangement>,
			"[logicwise] Requires instantiated arrangement for rearrange.\n"
			"  (e.g., cartesian_product_tuple{} is not an instantiated arrangement\n"
			"  because its arity is not specified.)");

		template<auto Index>
		static constexpr RawArrangement evaluate() noexcept { return{}; }
	};

}
