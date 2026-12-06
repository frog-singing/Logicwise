// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/element.h>


//逻辑导向::细节
namespace logicwise::detail
{
	//物料::扩展核心 material::extended core================================================================================

	template<typename TraversalWorkshop>
	struct multi_type_list_traversal_extended_core
	{
		using basic_core_component = typename TraversalWorkshop::basic_core_component;

		//================================================================================

		struct elementwise : basic_core_component::elementwise
		{
			using basic_core_component::elementwise::fold;

			//================================================================================

			template<typename Accumulator, template<typename, typename...> typename>
			[[nodiscard]] static constexpr auto fold() noexcept { return type_element<Accumulator>{}; }

		};

		struct elementwise_with_index : basic_core_component::elementwise_with_index
		{
			using basic_core_component::elementwise_with_index::fold_with_index;

			//================================================================================

			template<typename Accumulator, template<auto, typename, typename...> typename>
			[[nodiscard]] static constexpr auto fold_with_index() noexcept { return type_element<Accumulator>{}; }

		};

		struct rangewise : basic_core_component::rangewise
		{
			using basic_core_component::rangewise::rangewise_fold;

			//================================================================================

			template<typename Accumulator, template<typename, auto> typename>
			[[nodiscard]] static constexpr auto rangewise_fold() noexcept { return type_element<Accumulator>{}; }

		};

		struct rangewise_with_index : basic_core_component::rangewise_with_index
		{
			using basic_core_component::rangewise_with_index::rangewise_fold_with_index;

			//================================================================================

			template<typename Accumulator, template<auto, typename, auto> typename>
			[[nodiscard]] static constexpr auto rangewise_fold_with_index() noexcept { return type_element<Accumulator>{}; }

		};

	};
	
	template<typename TraversalWorkshop>
		requires TraversalWorkshop::constraint::traversable_extent
	struct multi_type_list_traversal_extended_core<TraversalWorkshop>
	{
		using basic_core_component	= typename TraversalWorkshop::basic_core_component;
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

		struct elementwise : basic_core_component::elementwise
		{
			using basic_core_component::elementwise::fold;

			//================================================================================

			template<
				typename InitialAccumulator,
				template<typename Accumulator, typename... Type> typename ToTypeCombinator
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

			//================================================================================

			template<
				typename InitialAccumulator,
				template<typename Accumulator, typename... Type> typename ToTypeCombinator
			>
			static constexpr auto fold()
			{
				error_reporter::template unable_to_initiate_fold<InitialAccumulator>();

				return type_element<InitialAccumulator>{};
			}

		};

		struct elementwise_with_index : basic_core_component::elementwise_with_index
		{
			using basic_core_component::elementwise_with_index::fold_with_index;

			//================================================================================

			template<
				typename InitialAccumulator,
				template<auto Index, typename Accumulator, typename... Type> typename ToTypeCombinator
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
				template<auto Index, typename Accumulator, typename... Type> typename ToTypeCombinator
			>
			static constexpr auto fold_with_index()
			{
				error_reporter::template unable_to_initiate_fold<InitialAccumulator>();

				return type_element<InitialAccumulator>{};
			}

		};

		struct rangewise : basic_core_component::rangewise
		{
			using basic_core_component::rangewise::rangewise_fold;

			//================================================================================

			template<
				typename InitialAccumulator,
				template<typename Accumulator, auto View> typename ToTypeCombinator
			>
				requires material_agent::template alias_rangewise_to_type_combinator_folder<ToTypeCombinator>
			::template foldable<InitialAccumulator, initial_index>
			[[nodiscard]] static constexpr auto rangewise_fold()
			{
				return execute_traversal< typename traversal_executor::template fold_into_type<
					InitialAccumulator,
					typename material_agent::template alias_rangewise_to_type_combinator_folder<ToTypeCombinator>
				> >();
			}

			//================================================================================

			template<
				typename InitialAccumulator,
				template<typename Accumulator, auto View> typename ToTypeCombinator
			>
			static constexpr auto rangewise_fold()
			{
				error_reporter::template unable_to_initiate_fold<InitialAccumulator>();

				return type_element<InitialAccumulator>{};
			}

		};

		struct rangewise_with_index : basic_core_component::rangewise_with_index
		{
			using basic_core_component::rangewise_with_index::rangewise_fold_with_index;

			//================================================================================

			template<
				typename InitialAccumulator,
				template<auto Index, typename Accumulator, auto View> typename ToTypeCombinator
			>
				requires material_agent::template alias_rangewise_to_type_combinator_with_index_folder<ToTypeCombinator>
			::template foldable<InitialAccumulator, initial_index>
			[[nodiscard]] static constexpr auto rangewise_fold_with_index()
			{
				return execute_traversal< typename traversal_executor::template fold_into_type<
					InitialAccumulator,
					typename material_agent::template alias_rangewise_to_type_combinator_with_index_folder<ToTypeCombinator>
				> >();
			}

			//================================================================================

			template<
				typename InitialAccumulator,
				template<auto Index, typename Accumulator, auto View> typename ToTypeCombinator
			>
			static constexpr auto rangewise_fold_with_index()
			{
				error_reporter::template unable_to_initiate_fold<InitialAccumulator>();

				return type_element<InitialAccumulator>{};
			}

		};

	};

}
