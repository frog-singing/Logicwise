// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/mode/query/template/executor.h>
#include <logicwise/semantics/material/component/default_content/multi_type_list.h>
#include <logicwise/semantics/material/component/error_reporter/multi_type_list.h>
#include <logicwise/semantics/material/component/extended_core/multi_type_list/query.h>
#include "agent.h"


//逻辑导向::细节
namespace logicwise::detail
{
	//语义::物料 semantics::material================================================================================

	//确保 List 是 type_list 的实例
	template<typename... List>
	struct multipartite_type_list_query_protocol
	{
		using material_agent	= multipartite_type_list_agent<List...>;
		using query_executor	= template_query_executor<material_agent>;
		using default_content	= multi_type_list_default_content;
		using error_reporter	= multi_type_list_error_reporter<material_agent>;

		template<typename QueryWorkshop>
		using extended_core = multi_type_list_query_extended_core<QueryWorkshop>;

	};

}
