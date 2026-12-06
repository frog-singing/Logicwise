// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include "resolve_module.h"


//逻辑导向::细节
namespace logicwise::detail
{
	//语义 semantics================================================================================

	template<typename Protocol, typename Workshop>
	struct core_resolver
	{
		using core = typename Workshop::basic_core;
	};

	template<typename Protocol, typename Workshop>
		requires requires { typename Protocol::template extended_core<Workshop>::core; }
	struct core_resolver<Protocol, Workshop>
	{
		using core = typename Protocol::template extended_core<Workshop>::core;
	};

	template<typename Protocol, typename Workshop>
		requires(
			requires { typename Protocol::template extended_core<Workshop>; } &&
			(!requires { typename Protocol::template extended_core<Workshop>::core; })
		)
	struct core_resolver<Protocol, Workshop>
	{
		using core = resolve_module<
			typename Protocol::material_agent,
			typename Protocol::template extended_core<Workshop>
		>;
	};

	template<typename Protocol, typename Workshop>
	using resolve_core = typename core_resolver<Protocol, Workshop>::core;

}
