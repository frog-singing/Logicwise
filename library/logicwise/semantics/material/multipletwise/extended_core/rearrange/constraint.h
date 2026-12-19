// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/arrangement/type.h>
#include <type_traits> //用于 std::remove_cvref_t (C++20)


//逻辑导向::细节
namespace logicwise::detail
{
	//语义::物料::逐多元组 semantics::material::multipletwise================================================================================

	template<typename ComputationOperator, typename ExtentTrait>
	struct rearrange_constraint
	{
		template<typename Arranger>
		static constexpr bool valid_arranger{ true };
	};

	template<typename ComputationOperator, typename ExtentTrait>
		requires ExtentTrait::traversable
	struct rearrange_constraint<ComputationOperator, ExtentTrait>
	{
		template<typename Arranger>
		static constexpr bool valid_arranger = ComputationOperator
			::template type_function_evaluator<Arranger>
			::template evaluatable<ExtentTrait::probe_index, [] <typename TargetArrangement> {
				using RawArrangement = std::remove_cvref_t<TargetArrangement>;
				return Arrangement<RawArrangement> && InstantiatedArrangement<RawArrangement>;
			}>;
	};

}
