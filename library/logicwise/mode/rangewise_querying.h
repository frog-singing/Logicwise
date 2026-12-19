// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/arrangement/type.h>
#include "query/elementwise.h"
#include "query/pairwise.h"
#include "query/multipletwise.h"
#include "query/bipartite.h"
#include "query/bipartite_with_padding.h"
#include "query/multipartite.h"
#include "query/multipartite_with_padding.h"


//逻辑导向::细节
namespace logicwise::detail
{
	//模式::查询 mode::query================================================================================

	template<typename ModeOption, typename Arrangement>
	struct rangewise_querying_impl;

	template<typename ModeOption, ElementwiseArrangement Arrangement>
	struct rangewise_querying_impl<ModeOption, Arrangement>
	{
		using type = elementwise_querying<ModeOption, Arrangement>;
	};

	template<typename ModeOption, PairwiseArrangement Arrangement>
	struct rangewise_querying_impl<ModeOption, Arrangement>
	{
		using type = pairwise_querying<ModeOption, Arrangement>;
	};

	template<typename ModeOption, MultipletwiseArrangement Arrangement>
	struct rangewise_querying_impl<ModeOption, Arrangement>
	{
		using type = multipletwise_querying<ModeOption, Arrangement>;
	};

	template<typename ModeOption, BipartiteArrangement Arrangement>
	struct rangewise_querying_impl<ModeOption, Arrangement>
	{
		using type = bipartite_querying<ModeOption, Arrangement>;
	};

	template<typename ModeOption, UninstantiatedMultipartiteArrangement Arrangement>
	struct rangewise_querying_impl<ModeOption, Arrangement>
	{
		using type = multipartite_querying<ModeOption, Arrangement>;
	};


	template<typename ModeOption, typename Arrangement>
	using rangewise_querying = typename rangewise_querying_impl<ModeOption, Arrangement>::type;

}
