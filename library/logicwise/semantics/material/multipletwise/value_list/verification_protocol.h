// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/mode/verification/template/executor.h>
#include <logicwise/semantics/material/component/error_reporter/multi_value_list.h>
#include <logicwise/semantics/material/component/extended_core/multi_value_list/verification.h>
#include "agent.h"
#include <cstddef> //用于 std::size_t


//逻辑导向::细节
namespace logicwise::detail
{
	//语义::物料 semantics::material================================================================================

	//确保 List 是 value_list 的实例
	template<typename List, std::size_t Arity>
	struct multipletwise_value_list_verification_protocol
	{
		using material_agent		= multipletwise_value_list_agent<List, Arity>;
		using verification_executor	= template_verification_executor<material_agent>;
		using error_reporter		= multi_value_list_error_reporter<material_agent>;

		template<typename VerificationWorkshop>
		using extended_core = multi_value_list_verification_extended_core<VerificationWorkshop>;

	};

}
