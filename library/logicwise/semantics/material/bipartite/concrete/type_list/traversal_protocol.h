// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/semantics/material/multipartite/protocol_ticket/type_list/traversal.h>
#include <logicwise/semantics/material/multipartite/concrete/type_list/agent.h>


//逻辑导向::细节
namespace logicwise::detail
{
	//语义::物料 semantics::material================================================================================

	//确保 ListA, ListB 是 type_list 的实例
	template<typename ListA, typename ListB>
	using bipartite_type_list_traversal_protocol =
		multipartite_type_list_traversal_protocol_ticket<
			multipartite_type_list_agent<ListA, ListB>
		>;

}
