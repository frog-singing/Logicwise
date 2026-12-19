// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/semantics/computation/template_unary_computation_operator.h>
#include "computation_primitive.h"
#include "constraint.h"
#include "adaptor.h"
#include "error_reporter.h"


//逻辑导向::细节
namespace logicwise::detail
{
	//语义::物料::逐多元组 semantics::material::multipletwise================================================================================

	template<typename ViewWorkshop>
	struct rearrange_component
	{
		using extent_trait		= typename ViewWorkshop::extent_trait;
		using material_agent	= typename ViewWorkshop::material_agent;

		template<typename Adaptor>
		using new_view = typename ViewWorkshop::template new_view<Adaptor>;

		using CurrentView = typename ViewWorkshop::view;

		//--------------------------------------------------------------------------------

		using computation_operator = template_unary_computation_operator<
			rearrange_computation_primitive<material_agent>
		>;

		using constraint = rearrange_constraint<computation_operator, extent_trait>;
		using error_reporter = rearrange_error_reporter<material_agent>;

		//================================================================================

		struct component
		{
			template<typename Arranger>
				requires constraint::template valid_arranger<Arranger>
			static constexpr auto rearrange(Arranger&&)
			{
				return new_view< rearrange_adaptor<
					typename computation_operator::template type_function_evaluator<Arranger>
				> >{};
			}

			//================================================================================

			template<typename Arranger>
			static constexpr auto rearrange(Arranger&&)
			{
				error_reporter::template incompatible_arranger<Arranger>();

				return CurrentView{};
			}
		};

	};

}
