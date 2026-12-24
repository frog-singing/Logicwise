// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/quantifier.h>
#include <logicwise/arrangement/algebra/view_arrangement.h>
#include <logicwise/mode/verification/template/workshop.h>
#include <logicwise/mode/traversal/template/workshop.h>
#include <logicwise/mode/query/template/workshop.h>
#include <logicwise/semantics/material/multipartite/protocol_ticket/value_list/verification.h>
#include <logicwise/semantics/material/multipartite/protocol_ticket/value_list/traversal.h>
#include <logicwise/semantics/material/multipartite/protocol_ticket/value_list/query.h>


//逻辑导向::细节
namespace logicwise::detail
{
	//语义::物料 semantics::material================================================================================

	template<typename MaterialAgent, auto Data>
	struct multipartite_value_list_view_shifter
	{
		using view_arrangement = typename multipartite_view_arrangement<MaterialAgent::extent>
			::template with_data<Data>;

		using instantiated_view_arrangement = typename view_arrangement
			::template arrangement<MaterialAgent::arity>;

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
					multipartite_value_list_verification_protocol_ticket<MaterialAgent>;

				return typename template_verification_workshop<
					VerificationProtocol,
					TargetQuantifier,
					instantiated_view_arrangement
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
					multipartite_value_list_traversal_protocol_ticket<MaterialAgent>;

				return typename template_traversal_workshop<
					TraversalProtocol,
					instantiated_view_arrangement,
					typename instantiated_view_arrangement::forward_index_traverser
				>::traversal{};
			}

			static constexpr auto to_query()
			{
				using QueryProtocol =
					multipartite_value_list_query_protocol_ticket<MaterialAgent>;

				return typename template_query_workshop<
					QueryProtocol,
					instantiated_view_arrangement
				>::query{};
			}

		};

	};

}
