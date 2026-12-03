// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <manipond/exosuit/error/error_context.h>
#include <manipond/exosuit/work_in_progress/area_ahead.h>


//外装件 exosuit================================================================================

//逻辑导向::细节::类型维度
namespace logicwise::detail::typewise
{
	using manipond::exosuit::typewise::error_context;

}

//逻辑导向::细节::值维度
namespace logicwise::detail::valuewise
{
	using manipond::exosuit::valuewise::error_context;

}

//逻辑导向::细节
namespace logicwise::detail
{
	using manipond::exosuit::area_ahead;
	using manipond::exosuit::explore_later;

}
