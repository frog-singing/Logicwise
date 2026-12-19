// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/semantics/material/multipartite/protocol_ticket/value_list/verification.h>
#include "agent.h"


//逻辑导向::细节
namespace logicwise::detail
{
	//语义::物料 semantics::material================================================================================

	//确保 List 是 value_list 的实例
	template<typename... List>
	using multipartite_value_list_verification_protocol =
		multipartite_value_list_verification_protocol_ticket<
			multipartite_value_list_agent<List...>
		>;

}
