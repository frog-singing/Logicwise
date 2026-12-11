// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/arrangement/view_arrangement/view_arrangement.h>
#include <logicwise/mode/view/template/adaptor.h>
#include <logicwise/semantics/material/component/error_reporter/multi_value_list.h>
#include <logicwise/semantics/material/component/extended_core/multi_value_list/view.h>
#include <logicwise/semantics/material/component/materializer/multi_value_list.h>
#include <logicwise/semantics/material/multipartite/concrete/value_list/agent.h>


//逻辑导向::细节
namespace logicwise::detail
{
	//语义::物料 semantics::material================================================================================

	//确保 List 是 value_list 的实例
	template<typename ListA, typename ListB>
	struct bipartite_value_list_view_protocol
	{
		using material_agent	= multipartite_value_list_agent<ListA, ListB>;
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
		struct shifter
		{
			[[nodiscard]] static constexpr auto to_arrangement()
			{
				return typename bipartite_view_arrangement<material_agent::extent>
					::template with_data<Data>{};
			}

		};

	};

}
