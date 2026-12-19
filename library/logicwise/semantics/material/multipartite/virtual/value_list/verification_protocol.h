// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/semantics/material/multipartite/protocol_ticket/value_list/verification.h>
#include "agent.h"
#include <cstddef> //用于 std::size_t


//逻辑导向::细节
namespace logicwise::detail
{
	//语义::物料 semantics::material================================================================================

	//确保 List 能够被 Translation 解析
	template<typename... List>
	struct virtual_multipartite_value_list_verification_protocol
	{
		template<template<std::size_t Arity> typename Translation>
		using with_translation = multipartite_value_list_verification_protocol_ticket<
			typename virtual_multipartite_value_list_agent<List...>
			::template with_translation<Translation>
		>;
	};

}
