// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <version> //用于 __cpp_constexpr (C++23)，C++20标准
#include <logicwise/external_detail/cxx_standard.h>

#include "type.h"
#include "index_sequencer.h"


//逻辑导向::细节
namespace logicwise::detail
{
	//索引 index================================================================================

	template<typename Arrangement, typename IndexTraverserType, auto Extent>
	constexpr auto initial_view_data() noexcept
	{
		using IndexSequencer = index_sequencer<Arrangement, IndexTraverserType, Extent>;

#if defined(__cpp_constexpr) && LOGICWISE_CXX_STANDARD >= LOGICWISE_CXX_23
		//C++23
		static constexpr auto IndexArray{ IndexSequencer::generate_index_array() };
#else
		//C++20
		constexpr auto IndexArray{ IndexSequencer::generate_index_array() };
#endif
		
		return ViewData{ IndexArray, 0, IndexArray.size() };
	}

}
