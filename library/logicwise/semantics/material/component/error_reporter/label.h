// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <cstddef> //用于 std::size_t


//逻辑导向::细节
namespace logicwise::detail
{
	//物料::报错器 material::error reporter================================================================================

	template<typename> struct expected_index_type {};
	template<auto> struct current_index {};

	template<typename> struct context_index_type {};
	template<std::size_t> struct context_arity {};

}
