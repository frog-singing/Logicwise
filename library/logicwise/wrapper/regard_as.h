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
	struct regard_as_impl
	{
		static_assert(typewise::error_context<Range>,
			"[logicwise] Error: Incompatible Range!\n"
			"Expected: pure type list or pure value list.");
	};

	template<typewise::List Range, typename RelationalStructure>
		requires (!RelationalStructure::template proven<Range>)
	struct regard_as_impl<Range, RelationalStructure>
	{
		using range = typename as_type_list<Range>::template apply<RelationalStructure::template of>;
	};

	template<valuewise::List Range, typename RelationalStructure>
		requires (!RelationalStructure::template proven<Range>)
	struct regard_as_impl<Range, RelationalStructure>
	{
		using range = typename as_value_list<Range>::template apply<RelationalStructure::template of>;
	};

	template<typename Range, typename RelationalStructure>
		requires RelationalStructure::template proven<Range>
	struct regard_as_impl<Range, RelationalStructure>
	{
		using range = Range;
	};

	template<typename Range, typename RelationalStructure>
	using regard_as = typename regard_as_impl<Range, RelationalStructure>::range;

}


//逻辑导向::包装器
namespace logicwise::wrapper
{
	using detail::regard_as;

}
