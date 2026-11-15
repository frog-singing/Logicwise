// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/list.h>


//语义 semantics================================================================================

//逻辑维度::细节::类型维度
namespace logicwise::detail::typewise
{
	template<typename TargetListBatch>
	concept ListBatch =
		typewise::List<TargetListBatch> && (as_type_list<TargetListBatch>::size > 0) &&
		(as_type_list<TargetListBatch>::invoke([] <typename... TargetList> {
			return (... && List<TargetList>);
		}));

}

//逻辑维度::细节::值维度
namespace logicwise::detail::valuewise
{
	template<typename TargetListBatch>
	concept ListBatch =
		typewise::List<TargetListBatch> && (as_type_list<TargetListBatch>::size > 0) &&
		(as_type_list<TargetListBatch>::invoke([] <typename... TargetList> {
			return (... && List<TargetList>);
		}));

}
