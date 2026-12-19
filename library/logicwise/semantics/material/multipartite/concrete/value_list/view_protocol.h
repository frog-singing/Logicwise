// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/mode/view/template/adaptor.h>
#include <logicwise/semantics/material/component/error_reporter/multi_value_list.h>
#include <logicwise/semantics/material/component/extended_core/multi_value_list/view.h>
#include <logicwise/semantics/material/component/materializer/multi_value_list.h>
#include "agent.h"
#include "view_shifter.h"


namespace logicwise::detail
{
	template<typename MaterialAgent>
	struct multipartite_value_list_view_protocol_ticket;
}


//逻辑导向::细节
namespace logicwise::detail
{
	//语义::物料 semantics::material================================================================================

	//确保 List 是 value_list 的实例
	template<typename... List>
	using multipartite_value_list_view_protocol =
		multipartite_value_list_view_protocol_ticket<
			multipartite_value_list_agent<List...>
		>;

	template<typename MaterialAgent>
	struct multipartite_value_list_view_protocol_ticket
	{
		using material_agent	= MaterialAgent;
		using view_adaptor		= template_view_adaptor;
		using error_reporter	= multi_value_list_error_reporter<material_agent>;

		template<typename ViewWorkshop>
		using extended_core = multi_value_list_view_extended_core<ViewWorkshop>;

		template<auto Data>
		struct materializer
			: multi_value_list_materializer<material_agent, Data>::elementwise
			, multi_value_list_materializer<material_agent, Data>::rangewise
		{};

		template<auto Data>
		using shifter = typename multipartite_value_list_view_shifter<material_agent, Data>::shifter;

	};

}
