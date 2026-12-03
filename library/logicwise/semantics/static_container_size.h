// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/exosuit.h>
#include <concepts> //用于 std::convertible_to，C++20标准
#include <type_traits> //用于 std::remove_cvref_t (C++20)
#include <cstddef> //用于 std::size_t
#include <tuple> //用于 std::tuple_size, std::tuple_size_v
#include <span> //用于 std::dynamic_extent


//逻辑导向::细节
namespace logicwise::detail
{
	//语义 semantics================================================================================

	template<typename ContainerType>
	inline constexpr std::size_t static_container_size = []{

		using RawType = std::remove_cvref_t<ContainerType>;

		if constexpr		( requires{	{ RawType::size						} -> std::convertible_to<std::size_t>;	}	)
							{ return	  RawType::size;																}

		else if constexpr	( requires{	{ RawType::size()					} -> std::convertible_to<std::size_t>;	}	)
							{ return	  RawType::size();																}
		//tuple-like
		else if constexpr	( requires{	{ std::tuple_size<RawType>::value	} -> std::convertible_to<std::size_t>;	}	)
							{ return	  std::tuple_size_v<RawType>;													}
		//span
		else if constexpr	( requires{	{ RawType::extent					} -> std::convertible_to<std::size_t>;	}
							  &&		  RawType::extent != std::dynamic_extent									  	)
							{ return	  RawType::extent;																}

		else if constexpr	( requires{	{ RawType{}.size()					} -> std::convertible_to<std::size_t>;	}	)
							{ return	  RawType{}.size();																}

		else
		{
			static_assert(typewise::error_context<RawType>,
				"[logicwise] Requires static size for container.");

			return 0;
		}
	}();

}
