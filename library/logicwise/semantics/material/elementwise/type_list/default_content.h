// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <concepts> //用于 std::same_as，C++20标准


//逻辑导向::细节
namespace logicwise::detail
{
	//语义::物料 semantics::material================================================================================

	template<typename Type = void>
		requires std::same_as<Type, void>
	struct null_type { using type = void; };

	struct type_list_default_content
	{
		static constexpr auto null_object = null_type{};

	};

}
