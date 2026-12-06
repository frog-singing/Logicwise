// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once


//逻辑导向::细节
namespace logicwise::detail
{
	//语义 semantics================================================================================

	template<typename Protocol, auto Data>
	struct shifter_resolver
	{
		struct shifter {};
	};

	template<typename Protocol, auto Data>
		requires requires { typename Protocol::template shifter<Data>; }
	struct shifter_resolver<Protocol, Data>
	{
		using shifter = typename Protocol::template shifter<Data>;
	};

	template<typename Protocol, auto Data>
	using resolve_shifter = typename shifter_resolver<Protocol, Data>::shifter;

}
