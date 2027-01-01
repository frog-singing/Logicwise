// Logicwise
// Copyright (c) 2027 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/exosuit.h>
#include <logicwise/external_detail/list.h>
#include <logicwise/index/initial_view_data.h>
#include <logicwise/semantics/material/bipartite/virtual/type_list/view_protocol.h>
#include <logicwise/semantics/material/bipartite/virtual/value_list/view_protocol.h>

#include "template/workshop.h"


//逻辑导向::细节
namespace logicwise::detail
{
	//模式::视图 mode::view================================================================================

	struct virtual_bipartite_view_material_inlet
	{
		template<typename ModeOption, typename Arrangement, typename Translation>
		struct [[nodiscard]] typewise
		{
			template<detail::typewise::List WrapperInstanceA, detail::typewise::List WrapperInstanceB>
			static constexpr auto between()
			{
				using ViewProtocol =
					typename virtual_bipartite_type_list_view_protocol<
						as_type_list<WrapperInstanceA>,
						as_type_list<WrapperInstanceB>
					>::template with_translation<Translation>;

				return typename template_view_workshop<
					ViewProtocol,					
					initial_view_data<
						Arrangement,
						typename ModeOption::template index_traverser<Arrangement>,
						ViewProtocol::material_agent::extent
					>()
				>::view{};
			}

			template<typename WrapperInstanceA, typename WrapperInstanceB>
			static constexpr auto between()
			{
				static_assert(detail::typewise::error_context<WrapperInstanceA, WrapperInstanceB>,
					"[logicwise] Error: Incompatible wrapper instance!\n"
					"Expected: a pure type list and a pure type list.");

				return false;
			}

		};

		template<typename ModeOption, typename Arrangement, typename Translation>
		struct [[nodiscard]] valuewise
		{
			template<detail::valuewise::List WrapperInstanceA, detail::valuewise::List WrapperInstanceB>
			static constexpr auto between()
			{
				using ViewProtocol =
					typename virtual_bipartite_value_list_view_protocol<
						as_value_list<WrapperInstanceA>,
						as_value_list<WrapperInstanceB>
					>::template with_translation<Translation>;

				return typename template_view_workshop<
					ViewProtocol,
					initial_view_data<
						Arrangement,
						typename ModeOption::template index_traverser<Arrangement>,
						ViewProtocol::material_agent::extent
					>()
				>::view{};
			}

			template<typename WrapperInstanceA, typename WrapperInstanceB>
			static constexpr auto between()
			{
				static_assert(detail::typewise::error_context<WrapperInstanceA, WrapperInstanceB>,
					"[logicwise] Error: Incompatible wrapper instance!\n"
					"Expected: a pure value list and a pure value list.");

				return false;
			}

		};

		template<typename ModeOption, typename Arrangement, typename Translation>
		struct [[nodiscard]] type_value
		{
			template<detail::typewise::List WrapperInstanceA, detail::valuewise::List WrapperInstanceB>
			static constexpr auto between()
			{
				detail::explore_later<WrapperInstanceA, WrapperInstanceB>();
				return false;

				/*
				using ViewProtocol =
					typename virtual_bipartite_type_list_value_list_view_protocol<
						as_type_list<WrapperInstanceA>,
						as_value_list<WrapperInstanceB>
					>::template with_translation<Translation>;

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
				static_assert(detail::typewise::error_context<WrapperInstanceA, WrapperInstanceB>,
					"[logicwise] Error: Incompatible wrapper instance!\n"
					"Expected: a pure type list and a pure value list.");

				return false;
			}

		};

		template<typename ModeOption, typename Arrangement, typename Translation>
		struct [[nodiscard]] value_type
		{
			template<detail::valuewise::List WrapperInstanceA, detail::typewise::List WrapperInstanceB>
			static constexpr auto between()
			{
				detail::explore_later<WrapperInstanceA, WrapperInstanceB>();
				return false;

				/*
				using ViewProtocol =
					typename virtual_bipartite_value_list_type_list_view_protocol<
						as_value_list<WrapperInstanceA>,
						as_type_list<WrapperInstanceB>
					>::template with_translation<Translation>;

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
				static_assert(detail::typewise::error_context<WrapperInstanceA, WrapperInstanceB>,
					"[logicwise] Error: Incompatible wrapper instance!\n"
					"Expected: a pure value list and a pure type list.");

				return false;
			}

		};

	};

}
