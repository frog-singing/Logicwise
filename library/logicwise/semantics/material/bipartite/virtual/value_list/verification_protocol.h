// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/semantics/material/multipartite/protocol_ticket/value_list/verification.h>
#include <logicwise/semantics/material/multipartite/virtual/value_list/agent.h>
#include <cstddef> //用于 std::size_t


//逻辑导向::细节
namespace logicwise::detail
{
	//语义::物料 semantics::material================================================================================

	//确保 ListA, ListB 能够被 Translation 解析
	template<typename ListA, typename ListB>
	struct virtual_bipartite_value_list_verification_protocol
	{
		template<template<std::size_t Arity> typename Translation>
		using with_translation = multipartite_value_list_verification_protocol_ticket<
			typename virtual_multipartite_value_list_agent<ListA, ListB>
			::template with_translation<Translation>
		>;
	};

}
