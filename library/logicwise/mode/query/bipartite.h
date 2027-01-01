// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/exosuit.h>
#include <logicwise/external_detail/list.h>
#include <logicwise/external_detail/vector_like.h>
#include <logicwise/semantics/material/bipartite/concrete/type_list/query_protocol.h>
#include <logicwise/semantics/material/bipartite/concrete/value_list/query_protocol.h>

#include "template/workshop.h"
#include "instance/workshop.h"
#include <utility> //用于 std::forward


//逻辑导向::细节
namespace logicwise::detail
{
	//模式::查询 mode::query================================================================================

	template<typename ModeOption, typename Arrangement>
	struct bipartite_querying
	{
		template<typewise::List WrapperInstanceA, typewise::List WrapperInstanceB>
		static constexpr auto between()
		{
			using QueryProtocol = bipartite_type_list_query_protocol<
				as_type_list<WrapperInstanceA>,
				as_type_list<WrapperInstanceB>
			>;

			return typename template_query_workshop<
				QueryProtocol,
				Arrangement
			>::query{};
		}

		template<valuewise::List WrapperInstanceA, valuewise::List WrapperInstanceB>
		static constexpr auto between()
		{
			using QueryProtocol = bipartite_value_list_query_protocol<
				as_value_list<WrapperInstanceA>,
				as_value_list<WrapperInstanceB>
			>;

			return typename template_query_workshop<
				QueryProtocol,
				Arrangement
			>::query{};
		}

		template<typewise::List WrapperInstanceA, valuewise::List WrapperInstanceB>
		static constexpr auto between()
		{
			detail::explore_later<WrapperInstanceA, WrapperInstanceB>();
			return false;

			/*
			using QueryProtocol = bipartite_type_list_value_list_query_protocol<
				as_type_list<WrapperInstanceA>,
				as_value_list<WrapperInstanceB>
			>;

			return typename template_query_workshop<
				QueryProtocol,
				Arrangement
			>::query{};
			*/
		}

		template<valuewise::List WrapperInstanceA, typewise::List WrapperInstanceB>
		static constexpr auto between()
		{
			detail::explore_later<WrapperInstanceA, WrapperInstanceB>();
			return false;

			/*
			using QueryProtocol = bipartite_value_list_type_list_query_protocol<
				as_value_list<WrapperInstanceA>,
				as_type_list<WrapperInstanceB>
			>;

			return typename template_query_workshop<
				QueryProtocol,
				Arrangement
			>::query{};
			*/
		}

		template<VectorLike ContainerTypeA, VectorLike ContainerTypeB>
		static constexpr auto between(ContainerTypeA&& containerA, ContainerTypeB&& containerB)
		{
			detail::explore_later<ContainerTypeA, ContainerTypeB>();
			return false;
		}

		template<typewise::List WrapperInstance, VectorLike ContainerType>
		static constexpr auto between(ContainerType&& container)
		{
			detail::explore_later<WrapperInstance, ContainerType>();
			return false;
		}

		template<valuewise::List WrapperInstance, VectorLike ContainerType>
		static constexpr auto between(ContainerType&& container)
		{
			detail::explore_later<WrapperInstance, ContainerType>();
			return false;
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
				"[logicwise] Error: Incompatible container!\n"
				"Expected: vector-like container.");

			return false;
		}

		template<typename WrapperInstance, typename ContainerType>
		static constexpr auto between(ContainerType&&)
		{
			static_assert(typewise::error_context<WrapperInstance, ContainerType>,
				"[logicwise] Error: Incompatible wrapper instance or container!\n"
				"Expected wrapper instance: pure type list or pure value list.\n"
				"Expected container: vector-like container.");

			return false;
		}

	};

}
