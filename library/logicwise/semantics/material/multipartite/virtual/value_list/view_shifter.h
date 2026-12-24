// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/quantifier.h>
#include <logicwise/index/type.h>
#include <logicwise/mode/verification/template/workshop.h>
#include <logicwise/mode/traversal/template/workshop.h>
#include <logicwise/mode/query/template/workshop.h>
#include <logicwise/mode/view/template/workshop.h>
#include <logicwise/semantics/material/multipartite/protocol_ticket/value_list/verification.h>
#include <logicwise/semantics/material/multipartite/protocol_ticket/value_list/traversal.h>
#include <logicwise/semantics/material/multipartite/protocol_ticket/value_list/query.h>
#include <logicwise/semantics/material/multipartite/concrete/value_list/view_protocol.h>
#include <cstddef> //用于 std::size_t
#include <array> //用于 std::array


//逻辑导向::细节
namespace logicwise::detail
{
	//语义::物料 semantics::material================================================================================

	template<typename MaterialAgent, auto Data>
	struct virtual_multipartite_value_list_view_shifter
	{
		using translation = typename MaterialAgent::translation;

		using view_arrangement = typename translation
			::template view_arrangement<MaterialAgent::extent>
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

			static constexpr auto devirtualize()
			{
				using embedded_index_type = typename translation::embedded_index_type;

				using ConcreteViewProtocol = typename MaterialAgent
					::template apply<translation::template material_shifter>
					::template apply<multipartite_value_list_view_protocol>;

				constexpr std::size_t Size{ Data.size };

				constexpr auto ConcreteData = []{

					std::array<embedded_index_type, Size> concrete_index_array{};

					for (std::size_t i{ 0 }; i < Size; ++i)
					{
						concrete_index_array[i] = translation::project(Data[i]);
					}

					return ViewData{ concrete_index_array, 0, Size };
				}();

				return typename template_view_workshop<
					ConcreteViewProtocol,
					ConcreteData
				>::view{};
			}

		};

	};

}
