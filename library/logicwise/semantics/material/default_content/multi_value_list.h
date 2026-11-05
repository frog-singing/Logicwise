// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/list.h>
#include <logicwise/index/type.h>
#include <logicwise/mode/view/template/workshop.h>
#include <logicwise/semantics/material/elementwise/value_list/view_protocol.h>


//逻辑维度::细节
namespace logicwise::detail
{
	//语义::默认内容 semantics::default content================================================================================

	struct multi_value_list_default_content
	{
		static constexpr auto null_object =
			typename template_view_workshop<
				value_list_view_protocol<value_list<>>,
				ViewData<std::size_t, 0>{ {}, 0, 0 }
			>::view{};

	};

}
