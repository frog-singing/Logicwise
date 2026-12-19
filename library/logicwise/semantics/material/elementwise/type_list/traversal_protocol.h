// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/element.h>
#include <logicwise/mode/traversal/template/executor.h>
#include "agent.h"
#include "error_reporter.h"


namespace logicwise::detail
{
	template<typename MaterialAgent>
	struct type_list_traversal_protocol_ticket;

	template<typename TraversalWorkshop>
	struct type_list_traversal_extended_core;
}


//逻辑导向::细节
namespace logicwise::detail
{
	//语义::物料 semantics::material================================================================================

	//确保 List 是 type_list 的实例
	template<typename List>
	using type_list_traversal_protocol =
		type_list_traversal_protocol_ticket<
			type_list_agent<List>
		>;

	template<typename MaterialAgent>
	struct type_list_traversal_protocol_ticket
	{
		using material_agent		= MaterialAgent;
		using traversal_executor	= template_traversal_executor<material_agent>;
		using error_reporter		= type_list_error_reporter;

		template<typename TraversalWorkshop>
		using extended_core = type_list_traversal_extended_core<TraversalWorkshop>;

	};

	template<typename TraversalWorkshop>
	struct type_list_traversal_extended_core
	{
		using basic_core = typename TraversalWorkshop::basic_core;

		//================================================================================

		struct core : basic_core
		{
			using basic_core::fold;
			using basic_core::fold_with_index;

			//================================================================================

			template<typename Accumulator, template<typename, typename> typename>
			[[nodiscard]] static constexpr auto fold() noexcept { return type_element<Accumulator>{}; }

			template<typename Accumulator, template<auto, typename, typename> typename>
			[[nodiscard]] static constexpr auto fold_with_index() noexcept { return type_element<Accumulator>{}; }

		};

	};

	template<typename TraversalWorkshop>
		requires TraversalWorkshop::constraint::traversable_extent
	struct type_list_traversal_extended_core<TraversalWorkshop>
	{
		using basic_core			= typename TraversalWorkshop::basic_core;
		using material_agent		= typename TraversalWorkshop::material_agent;
		using traversal_executor	= typename TraversalWorkshop::traversal_executor;
		using extent_trait			= typename TraversalWorkshop::extent_trait;
		using error_reporter		= typename TraversalWorkshop::error_reporter;

		template<typename Executor>
		static constexpr auto execute_traversal()
		{
			return TraversalWorkshop::template execute_traversal<Executor>();
		}

		//--------------------------------------------------------------------------------

		static constexpr auto initial_index = extent_trait::probe_index;

		//================================================================================

		struct core : basic_core
		{
			using basic_core::fold;
			using basic_core::fold_with_index;

			//================================================================================

			template<
				typename InitialAccumulator,
				template<typename Accumulator, typename Type> typename ToTypeCombinator
			>
				requires material_agent::template alias_to_type_combinator_folder<ToTypeCombinator>
			::template foldable<InitialAccumulator, initial_index>
				[[nodiscard]] static constexpr auto fold()
			{
				return execute_traversal< typename traversal_executor::template fold_into_type<
					InitialAccumulator,
					typename material_agent::template alias_to_type_combinator_folder<ToTypeCombinator>
				> >();
			}

			template<
				typename InitialAccumulator,
				template<auto Index, typename Accumulator, typename Type> typename ToTypeCombinator
			>
				requires material_agent::template alias_to_type_combinator_with_index_folder<ToTypeCombinator>
			::template foldable<InitialAccumulator, initial_index>
				[[nodiscard]] static constexpr auto fold_with_index()
			{
				return execute_traversal< typename traversal_executor::template fold_into_type<
					InitialAccumulator,
					typename material_agent::template alias_to_type_combinator_with_index_folder<ToTypeCombinator>
				> >();
			}

			//================================================================================

			template<
				typename InitialAccumulator,
				template<typename Accumulator, typename Type> typename ToTypeCombinator
			>
			static constexpr auto fold()
			{
				error_reporter::template unable_to_initiate_fold<InitialAccumulator>();

				return type_element<InitialAccumulator>{};
			}

			template<
				typename InitialAccumulator,
				template<auto Index, typename Accumulator, typename Type> typename ToTypeCombinator
			>
			static constexpr auto fold_with_index()
			{
				error_reporter::template unable_to_initiate_fold<InitialAccumulator>();

				return type_element<InitialAccumulator>{};
			}

		};

	};

}
