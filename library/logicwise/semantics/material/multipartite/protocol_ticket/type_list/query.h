// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/mode/query/template/executor.h>
#include <logicwise/semantics/material/component/default_content/multi_type_list.h>
#include <logicwise/semantics/material/component/error_reporter/multi_type_list.h>
#include <logicwise/semantics/material/component/extended_core/multi_type_list/query.h>


//逻辑导向::细节
namespace logicwise::detail
{
	//语义::物料 semantics::material================================================================================

	template<typename MaterialAgent>
	struct multipartite_type_list_query_protocol_ticket
	{
		using material_agent	= MaterialAgent;
		using query_executor	= template_query_executor<material_agent>;
		using default_content	= multi_type_list_default_content;
		using error_reporter	= multi_type_list_error_reporter<material_agent>;

		template<typename QueryWorkshop>
		using extended_core = multi_type_list_query_extended_core<QueryWorkshop>;

	};

}
