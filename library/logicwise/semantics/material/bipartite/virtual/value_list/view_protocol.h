// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/mode/view/template/adaptor.h>
#include <logicwise/semantics/material/multipartite/virtual/value_list/agent.h>
#include <logicwise/semantics/material/component/error_reporter/multi_value_list.h>
#include <logicwise/semantics/material/component/extended_core/multi_value_list/view.h>
#include <logicwise/semantics/material/component/materializer/multi_value_list.h>
#include "view_shifter.h"
#include <cstddef> //用于 std::size_t


namespace logicwise::detail
{
	template<typename MaterialAgent>
	struct virtual_bipartite_value_list_view_protocol_ticket;
}


//逻辑导向::细节
namespace logicwise::detail
{
	//语义::物料 semantics::material================================================================================

	//确保 ListA, ListB 能够被 Translation 解析
	template<typename ListA, typename ListB>
	struct virtual_bipartite_value_list_view_protocol
	{
		template<template<std::size_t Arity> typename Translation>
		using with_translation = virtual_bipartite_value_list_view_protocol_ticket<
			typename virtual_multipartite_value_list_agent<ListA, ListB>
			::template with_translation<Translation>
		>;
	};

	template<typename MaterialAgent>
	struct virtual_bipartite_value_list_view_protocol_ticket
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
		using shifter = typename virtual_bipartite_value_list_view_shifter<material_agent, Data>::shifter;

	};

}
