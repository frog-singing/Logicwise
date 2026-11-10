// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/exosuit.h>
#include <logicwise/external_detail/list.h>
#include <logicwise/external_detail/vector_like.h>
#include <logicwise/semantics/material/multipletwise/type_list/verification_protocol.h>
#include <logicwise/semantics/material/multipletwise/value_list/verification_protocol.h>

#include "template/workshop.h"
#include "instance/workshop.h"
#include <utility> //用于 std::forward


//逻辑维度::细节
namespace logicwise::detail
{
	//模式::验证 mode::verification================================================================================

	template<typename Quantifier, typename Arrangement>
	struct multipletwise_verification
	{
        template<typewise::List WrapperInstance>
        static constexpr auto in()
        {
            using List = as_type_list<WrapperInstance>;

			using VerificationProtocol =
                multipletwise_type_list_verification_protocol<List, Arrangement::arity>;

            return typename template_verification_workshop<
                VerificationProtocol,
                Quantifier,
                Arrangement
            >::verification{};
        }

        template<valuewise::List WrapperInstance>
        static constexpr auto in()
        {
            using List = as_value_list<WrapperInstance>;

			using VerificationProtocol =
                multipletwise_value_list_verification_protocol<List, Arrangement::arity>;

            return typename template_verification_workshop<
                VerificationProtocol,
                Quantifier,
                Arrangement
            >::verification{};
        }

        /*
        template<VectorLike ContainerType>
        static constexpr auto in(ContainerType&& container)
        {
            explore_later<ContainerType>();

            using VerificationProtocol =
                multipletwise_vector_like_container_verification_protocol<ContainerType, Arrangement::arity>;

            return typename instance_verification_workshop<
                VerificationProtocol,
                Quantifier,
                Arrangement
            >::verification{ std::forward<ContainerType>(container) };
        }
        */

        template<typename WrapperInstance>
        static constexpr auto in()
        {
            static_assert(dependent_false_v<WrapperInstance>,
                "[logicwise] Error: Incompatible wrapper instance!\n"
                "Expected: pure type list or pure value list.");

            return false;
        }

        template<typename ContainerType>
        static constexpr auto in(ContainerType&&)
        {
            static_assert(dependent_false_v<ContainerType>,
                "[logicwise] Error: Incompatible container!\n"
                "Expected: vector-like container.");

            return false;
        }

	};

}
