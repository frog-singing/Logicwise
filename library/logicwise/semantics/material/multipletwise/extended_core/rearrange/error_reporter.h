// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/exosuit.h>
#include <logicwise/semantics/material/component/error_reporter/label.h>


//逻辑导向::细节
namespace logicwise::detail
{
	//语义::物料::逐多元组 semantics::material::multipletwise================================================================================

	template<typename MaterialAgent>
	struct rearrange_error_reporter
	{
		using ContextArity = context_arity<MaterialAgent::arity>;

		template<typename Arranger, typename ContextArity = ContextArity>
		static constexpr void incompatible_arranger(ContextArity = {})
		{
			static_assert(typewise::error_context<ContextArity, Arranger>,
				"[logicwise] Error: Incompatible arranger signature!\n"
				"Expected non-capturing lambda: [] <auto LocalView>()\n"
				"{ return LocalView. ... .to_arrangement(); }\n"
				"  where the returned arrangement must be an instantiated arrangement\n"
				"  (e.g., cartesian_product_tuple{} is not an instantiated arrangement\n"
				"  because its arity is not specified.)");
		}

	};

}
