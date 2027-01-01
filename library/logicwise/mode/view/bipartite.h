// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/exosuit.h>
#include <logicwise/external_detail/list.h>
#include <logicwise/index/initial_view_data.h>
#include <logicwise/semantics/material/bipartite/concrete/type_list/view_protocol.h>
#include <logicwise/semantics/material/bipartite/concrete/value_list/view_protocol.h>

#include "template/workshop.h"


//逻辑导向::细节
namespace logicwise::detail
{
	//模式::视图 mode::view================================================================================

	template<typename ModeOption, typename Arrangement>
	struct bipartite_viewing
	{
		template<typewise::List WrapperInstanceA, typewise::List WrapperInstanceB>
		static constexpr auto between()
		{
			using ViewProtocol = bipartite_type_list_view_protocol<
				as_type_list<WrapperInstanceA>,
				as_type_list<WrapperInstanceB>
			>;

			return typename template_view_workshop<
				ViewProtocol,
				initial_view_data<
					Arrangement,
					typename ModeOption::template index_traverser<Arrangement>,
					ViewProtocol::material_agent::extent
				>()
			>::view{};
		}

		template<valuewise::List WrapperInstanceA, valuewise::List WrapperInstanceB>
		static constexpr auto between()
		{
			using ViewProtocol = bipartite_value_list_view_protocol<
				as_value_list<WrapperInstanceA>,
				as_value_list<WrapperInstanceB>
			>;

			return typename template_view_workshop<
				ViewProtocol,
				initial_view_data<
					Arrangement,
					typename ModeOption::template index_traverser<Arrangement>,
					ViewProtocol::material_agent::extent
				>()
			>::view{};
		}

		template<typewise::List WrapperInstanceA, valuewise::List WrapperInstanceB>
		static constexpr auto between()
		{
			detail::explore_later<WrapperInstanceA, WrapperInstanceB>();
			return false;

			/*
			using ViewProtocol = bipartite_type_list_value_list_view_protocol<
				as_type_list<WrapperInstanceA>,
				as_value_list<WrapperInstanceB>
			>;

			return typename template_view_workshop<
				ViewProtocol,
				initial_view_data<
					Arrangement,
					typename ModeOption::template index_traverser<Arrangement>,
					ViewProtocol::material_agent::extent
				>()
			>::view{};
			*/
		}

		template<valuewise::List WrapperInstanceA, typewise::List WrapperInstanceB>
		static constexpr auto between()
		{
			detail::explore_later<WrapperInstanceA, WrapperInstanceB>();
			return false;

			/*
			using ViewProtocol = bipartite_value_list_type_list_view_protocol<
				as_value_list<WrapperInstanceA>,
				as_type_list<WrapperInstanceB>
			>;

			return typename template_view_workshop<
				ViewProtocol,
				initial_view_data<
					Arrangement,
					typename ModeOption::template index_traverser<Arrangement>,
					ViewProtocol::material_agent::extent
				>()
			>::view{};
			*/
		}

		template<typename WrapperInstanceA, typename WrapperInstanceB>
		static constexpr auto between()
		{
			static_assert(typewise::error_context<WrapperInstanceA, WrapperInstanceB>,
				"[logicwise] Error: Incompatible wrapper instance!\n"
				"Expected: pure type list or pure value list.");

			return false;
		}

		template<typename ContainerTypeA, typename ContainerTypeB>
		static constexpr auto between(ContainerTypeA&&, ContainerTypeB&&)
		{
			static_assert(typewise::error_context<ContainerTypeA, ContainerTypeB>,
				"[logicwise] Instance view not supported.\n"
				"Hint: try 'to_value_list<Container>' to treat a container as a value list,\n"
				"  where <Container> must be an NTTP (non-type template parameter).");

			return false;
		}

		template<typename WrapperInstance, typename ContainerType>
		static constexpr auto between(ContainerType&&)
		{
			static_assert(typewise::error_context<WrapperInstance, ContainerType>,
				"[logicwise] Instance view not supported.\n"
				"Hint: try 'to_value_list<Container>' to treat a container as a value list,\n"
				"  where <Container> must be an NTTP (non-type template parameter).");

			return false;
		}

	};

}
