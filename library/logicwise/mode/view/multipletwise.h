// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/exosuit.h>
#include <logicwise/external_detail/list.h>
#include <logicwise/index/initial_view_data.h>
#include <logicwise/semantics/material/multipletwise/type_list/view_protocol.h>
#include <logicwise/semantics/material/multipletwise/value_list/view_protocol.h>
#include "template/workshop.h"


//逻辑导向::细节
namespace logicwise::detail
{
	//模式::视图 mode::view================================================================================

	template<typename ModeOption, typename Arrangement>
	struct multipletwise_viewing
	{
		template<typewise::List WrapperInstance>
		static constexpr auto in()
		{
			using List = as_type_list<WrapperInstance>;

			using ViewProtocol =
				multipletwise_type_list_view_protocol<List, Arrangement::arity>;

			return typename template_view_workshop<
				ViewProtocol,
				initial_view_data<
					Arrangement,
					typename ModeOption::template index_traverser<Arrangement>,
					ViewProtocol::material_agent::extent
				>()
			>::view{};
		}

		template<valuewise::List WrapperInstance>
		static constexpr auto in()
		{
			using List = as_value_list<WrapperInstance>;

			using ViewProtocol =
				multipletwise_value_list_view_protocol<List, Arrangement::arity>;

			return typename template_view_workshop<
				ViewProtocol,
				initial_view_data<
					Arrangement,
					typename ModeOption::template index_traverser<Arrangement>,
					ViewProtocol::material_agent::extent
				>()
			>::view{};
		}

		template<typename WrapperInstance>
		static constexpr auto in()
		{
			static_assert(typewise::error_context<WrapperInstance>,
				"[logicwise] Error: Incompatible wrapper instance!\n"
				"Expected: pure type list or pure value list.");

			return false;
		}

		template<typename ContainerType>
		static constexpr auto in(ContainerType&&)
		{
			static_assert(typewise::error_context<ContainerType>,
				"[logicwise] Instance view not supported.\n"
				"Hint: try 'to_value_list<Container>' to treat a contianer as a value list,\n"
				"  where <Container> must be an NTTP (non-type template parameter).");

			return false;
		}

	};

}
