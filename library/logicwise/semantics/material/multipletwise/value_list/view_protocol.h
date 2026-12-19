// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/mode/view/template/adaptor.h>
#include <logicwise/semantics/material/component/error_reporter/multi_value_list.h>
#include <logicwise/semantics/material/component/extended_core/multi_value_list/view.h>
#include <logicwise/semantics/material/component/materializer/multi_value_list.h>

//用于 rearrange 组件
#include <logicwise/semantics/assembly/resolve_module.h>
#include <logicwise/semantics/material/multipletwise/extended_core/rearrange/component.h>

#include "agent.h"
#include "view_shifter.h"
#include <cstddef> //用于 std::size_t


namespace logicwise::detail
{
	template<typename MaterialAgent>
	struct multipletwise_value_list_view_protocol_ticket;
}


//逻辑导向::细节
namespace logicwise::detail
{
	//语义::物料 semantics::material================================================================================

	//确保 List 是 value_list 的实例
	template<typename List, std::size_t Arity>
	using multipletwise_value_list_view_protocol =
		multipletwise_value_list_view_protocol_ticket<
			multipletwise_value_list_agent<List, Arity>
		>;

	template<typename MaterialAgent>
	struct multipletwise_value_list_view_protocol_ticket
	{
		using material_agent	= MaterialAgent;
		using view_adaptor		= template_view_adaptor;
		using error_reporter	= multi_value_list_error_reporter<material_agent>;

		template<typename ViewWorkshop>
		struct extended_core
		{
			using extended_core_module = multi_value_list_view_extended_core<ViewWorkshop>;

			struct core
				: resolve_module<material_agent, extended_core_module>
				, rearrange_component<ViewWorkshop>::component
			{};
		};

		template<auto Data>
		struct materializer
			: multi_value_list_materializer<material_agent, Data>::elementwise
			, multi_value_list_materializer<material_agent, Data>::rangewise
		{};

		template<auto Data>
		using shifter = typename multipletwise_value_list_view_shifter<material_agent, Data>::shifter;

	};

}
