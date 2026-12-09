// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/exosuit.h>
#include <logicwise/external_detail/list.h>
#include <logicwise/index/initial_view_data.h>
#include <logicwise/semantics/list_batch.h>
#include <logicwise/semantics/material/multipartite/virtual/type_list/view_protocol.h>
#include <logicwise/semantics/material/multipartite/virtual/value_list/view_protocol.h>
#include "template/workshop.h"
#include <cstddef> //用于 std::size_t


//逻辑导向::细节
namespace logicwise::detail
{
	//模式::视图 mode::view================================================================================

	struct virtual_multipartite_view_material_inlet
	{
		template<typename ModeOption, typename Arrangement,
			template<std::size_t Arity> typename Translation>
		struct [[nodiscard]] typewise
		{
			template<detail::typewise::List... WrapperInstance>
			static constexpr auto among()
			{
				constexpr std::size_t Arity{ sizeof...(WrapperInstance) };
				using ContextArrangement = typename Arrangement::template arrangement<Arity>;

				using ViewProtocol =
					typename virtual_multipartite_type_list_view_protocol<as_type_list<WrapperInstance>...>
					::template with_translation<Translation>;

				return typename template_view_workshop<
					ViewProtocol,
					initial_view_data<
						ContextArrangement,
						typename ModeOption::template index_traverser<ContextArrangement>,
						ViewProtocol::material_agent::extent
					>()
				>::view{};
			}

			template<typename... WrapperInstance>
			static constexpr auto among()
			{
				static_assert(detail::typewise::error_context<WrapperInstance...>,
					"[logicwise] Error: Incompatible wrapper instance pack!\n"
					"Expected: a pack of pure type lists.");

				return false;
			}

			template<detail::typewise::ListBatch WrapperInstanceBatch>
			static constexpr auto in_batch()
			{
				using Batch = as_type_list<WrapperInstanceBatch>;
				constexpr std::size_t Arity{ Batch::size };
				using ContextArrangement = typename Arrangement::template arrangement<Arity>;

				using ViewProtocol =
					typename Batch::template transform<as_type_list>
					::template apply<virtual_multipartite_type_list_view_protocol>
					::template with_translation<Translation>;

				return typename template_view_workshop<
					ViewProtocol,
					initial_view_data<
						ContextArrangement,
						typename ModeOption::template index_traverser<ContextArrangement>,
						ViewProtocol::material_agent::extent
					>()
				>::view{};
			}

			template<typename WrapperInstanceBatch>
			static constexpr auto in_batch()
			{
				static_assert(detail::typewise::error_context<WrapperInstanceBatch>,
					"[logicwise] Error: Incompatible wrapper instance batch!\n"
					"Expected: a batch of pure type lists.");

				return false;
			}

		};

		template<typename ModeOption, typename Arrangement,
			template<std::size_t Arity> typename Translation>
		struct [[nodiscard]] valuewise
		{
			template<detail::valuewise::List... WrapperInstance>
			static constexpr auto among()
			{
				constexpr std::size_t Arity{ sizeof...(WrapperInstance) };
				using ContextArrangement = typename Arrangement::template arrangement<Arity>;

				using ViewProtocol =
					typename virtual_multipartite_value_list_view_protocol<as_value_list<WrapperInstance>...>
					::template with_translation<Translation>;

				return typename template_view_workshop<
					ViewProtocol,
					initial_view_data<
						ContextArrangement,
						typename ModeOption::template index_traverser<ContextArrangement>,
						ViewProtocol::material_agent::extent
					>()
				>::view{};
			}

			template<typename... WrapperInstance>
			static constexpr auto among()
			{
				static_assert(detail::typewise::error_context<WrapperInstance...>,
					"[logicwise] Error: Incompatible wrapper instance pack!\n"
					"Expected: a pack of pure value lists.");

				return false;
			}

			template<detail::valuewise::ListBatch WrapperInstanceBatch>
			static constexpr auto in_batch()
			{
				using Batch = as_type_list<WrapperInstanceBatch>;
				constexpr std::size_t Arity{ Batch::size };
				using ContextArrangement = typename Arrangement::template arrangement<Arity>;

				using ViewProtocol =
					typename Batch::template transform<as_value_list>
					::template apply<virtual_multipartite_value_list_view_protocol>
					::template with_translation<Translation>;

				return typename template_view_workshop<
					ViewProtocol,
					initial_view_data<
						ContextArrangement,
						typename ModeOption::template index_traverser<ContextArrangement>,
						ViewProtocol::material_agent::extent
					>()
				>::view{};
			}

			template<typename WrapperInstanceBatch>
			static constexpr auto in_batch()
			{
				static_assert(detail::typewise::error_context<WrapperInstanceBatch>,
					"[logicwise] Error: Incompatible wrapper instance batch!\n"
					"Expected: a batch of pure value lists.");

				return false;
			}

		};

	};

}
