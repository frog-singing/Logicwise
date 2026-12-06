// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <utility> //用于 std::forward


//逻辑导向::细节
namespace logicwise::detail
{
	//物料::扩展核心 material::extended core================================================================================

	template<typename VerificationWorkshop>
	struct multi_type_list_verification_extended_core
	{
		using basic_core_component = typename VerificationWorkshop::basic_core_component;
		static constexpr bool default_verification_result = VerificationWorkshop::default_verification_result;

		//================================================================================

		struct elementwise : basic_core_component::elementwise
		{
			using basic_core_component::elementwise::satisfies;

			//================================================================================

			template<template<typename...> typename>
			[[nodiscard]] static constexpr bool satisfies() noexcept { return default_verification_result; }

		};

		struct elementwise_with_index : basic_core_component::elementwise_with_index {};

		struct rangewise : basic_core_component::rangewise {};

		struct rangewise_with_index : basic_core_component::rangewise_with_index {};

	};

	template<typename VerificationWorkshop>
		requires VerificationWorkshop::constraint::traversable_extent
	struct multi_type_list_verification_extended_core<VerificationWorkshop>
	{
		using basic_core_component	= typename VerificationWorkshop::basic_core_component;
		using material_agent		= typename VerificationWorkshop::material_agent;
		using verification_executor	= typename VerificationWorkshop::verification_executor;
		using extent_trait			= typename VerificationWorkshop::extent_trait;

		template<typename Executor, typename PredicateSolverType>
		static constexpr auto execute_verification(PredicateSolverType&& predicate_solver)
		{
			return VerificationWorkshop::template execute_verification<Executor>(std::forward<PredicateSolverType>(predicate_solver));
		}

		//--------------------------------------------------------------------------------

		static constexpr auto probe_index = extent_trait::probe_index;

		//================================================================================

		struct elementwise : basic_core_component::elementwise
		{
			using basic_core_component::elementwise::satisfies;

			//================================================================================

			template<template<typename...> typename Verifier>
			[[nodiscard]] static constexpr bool satisfies()
			{
				return execute_verification< typename verification_executor::satisfies >
					(typename material_agent::template trait_predicate_solver<Verifier, probe_index>{});
			}

		};

		struct elementwise_with_index : basic_core_component::elementwise_with_index {};

		struct rangewise : basic_core_component::rangewise {};

		struct rangewise_with_index : basic_core_component::rangewise_with_index {};

	};

}
