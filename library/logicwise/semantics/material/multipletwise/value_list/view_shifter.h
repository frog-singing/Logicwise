// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/quantifier.h>
#include <logicwise/arrangement/algebra/view_arrangement.h>
#include <logicwise/mode/verification/template/workshop.h>
#include <logicwise/mode/traversal/template/workshop.h>
#include <logicwise/mode/query/template/workshop.h>
#include "verification_protocol.h"
#include "traversal_protocol.h"
#include "query_protocol.h" 


//逻辑导向::细节
namespace logicwise::detail
{
	//语义::物料 semantics::material================================================================================

	template<typename MaterialAgent, auto Data>
	struct multipletwise_value_list_view_shifter
	{
		using view_arrangement = typename multipletwise_view_arrangement<MaterialAgent::extent>
			::template with_data<Data>;

		struct shifter
		{
			[[nodiscard]] static constexpr auto to_arrangement()
			{
				return view_arrangement{};
			}

			template<typename TargetQuantifier>
			static constexpr auto to_verification()
			{
				static_assert(Quantifier<TargetQuantifier>, "[logicwise] Invalid quantifier.");

				using VerificationProtocol =
					multipletwise_value_list_verification_protocol_ticket<MaterialAgent>;

				return typename template_verification_workshop<
					VerificationProtocol,
					TargetQuantifier,
					view_arrangement
				>::verification{};
			}

			template<typename Quantifier>
			static constexpr auto to_verification(Quantifier) //按值传递来剥离 cvref
			{
				return to_verification<Quantifier>();
			}

			static constexpr auto to_traversal()
			{
				using TraversalProtocol =
					multipletwise_value_list_traversal_protocol_ticket<MaterialAgent>;

				return typename template_traversal_workshop<
					TraversalProtocol,
					view_arrangement,
					typename view_arrangement::forward_index_traverser
				>::traversal{};
			}

			static constexpr auto to_query()
			{
				using QueryProtocol =
					multipletwise_value_list_query_protocol_ticket<MaterialAgent>;

				return typename template_query_workshop<
					QueryProtocol,
					view_arrangement
				>::query{};
			}

		};

	};

}
