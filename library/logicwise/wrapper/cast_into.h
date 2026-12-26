// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/exosuit.h>
#include <logicwise/external_detail/list.h>


//包装器 wrapper================================================================================

//逻辑导向::细节
namespace logicwise::detail
{
	template<typename Range, typename RelationalStructure>
	struct cast_into_impl
	{
		static_assert(typewise::error_context<Range>,
			"[logicwise] Error: Incompatible Range!\n"
			"Expected: pure type list or pure value list.");
	};

	template<typewise::List Range, typename RelationalStructure>
	struct cast_into_impl<Range, RelationalStructure>
	{
		using range = typename as_type_list<Range>::template apply<RelationalStructure::template wrapping>;
	};

	template<valuewise::List Range, typename RelationalStructure>
	struct cast_into_impl<Range, RelationalStructure>
	{
		using range = typename as_value_list<Range>::template apply<RelationalStructure::template wrapping>;
	};

	template<typename Range, typename RelationalStructure>
	using cast_into = typename cast_into_impl<Range, RelationalStructure>::range;

}


//逻辑导向::包装器
namespace logicwise::wrapper
{
	using detail::cast_into;

}
