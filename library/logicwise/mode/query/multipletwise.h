// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/exosuit.h>
#include <logicwise/external_detail/list.h>
#include <logicwise/external_detail/vector_like.h>
#include <logicwise/semantics/material/multipletwise/type_list/query_protocol.h>
#include <logicwise/semantics/material/multipletwise/value_list/query_protocol.h>

#include "template/workshop.h"
#include "instance/workshop.h"
#include <utility> //用于 std::forward


//逻辑导向::细节
namespace logicwise::detail
{
	//模式::查询 mode::query================================================================================

	template<typename ModeOption, typename Arrangement>
	struct multipletwise_querying
	{
        template<typewise::List WrapperInstance>
        static constexpr auto in()
        {
            using List = as_type_list<WrapperInstance>;

			using QueryProtocol =
                multipletwise_type_list_query_protocol<List, Arrangement::arity>;

            return typename template_query_workshop<
                QueryProtocol,
                Arrangement
            >::query{};
        }

        template<valuewise::List WrapperInstance>
        static constexpr auto in()
        {
            using List = as_value_list<WrapperInstance>;

			using QueryProtocol =
                multipletwise_value_list_query_protocol<List, Arrangement::arity>;

            return typename template_query_workshop<
                QueryProtocol,
                Arrangement
            >::query{};
        }

        template<VectorLike ContainerType>
        static constexpr auto in(ContainerType&& container)
        {
            detail::explore_later<ContainerType>();
			return false;

			/*
            using QueryProtocol =
                multipletwise_vector_like_container_query_protocol<ContainerType, Arrangement::arity>;

            return typename instance_query_workshop<
                QueryProtocol,
                Arrangement
            >::query{ std::forward<ContainerType>(container) };
			*/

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
                "[logicwise] Error: Incompatible container!\n"
                "Expected: vector-like container.");

            return false;
        }

	};

}
