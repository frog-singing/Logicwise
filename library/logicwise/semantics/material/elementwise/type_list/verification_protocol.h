// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/mode/verification/template/executor.h>
#include "agent.h"
#include "error_reporter.h"
#include <utility> //用于 std::forward


namespace logicwise::detail
{
	template<typename MaterialAgent>
	struct type_list_verification_protocol_ticket;

	template<typename VerificationWorkshop>
	struct type_list_verification_extended_core;
}


//逻辑导向::细节
namespace logicwise::detail
{
	//语义::物料 semantics::material================================================================================

	//确保 List 是 type_list 的实例
	template<typename List>
	using type_list_verification_protocol =
		type_list_verification_protocol_ticket<
			type_list_agent<List>
		>;

	template<typename MaterialAgent>
	struct type_list_verification_protocol_ticket
	{
		using material_agent		= MaterialAgent;
		using verification_executor	= template_verification_executor<material_agent>;
		using error_reporter		= type_list_error_reporter;

		template<typename VerificationWorkshop>
		using extended_core = type_list_verification_extended_core<VerificationWorkshop>;

	};

	template<typename VerificationWorkshop>
	struct type_list_verification_extended_core
	{
		using basic_core = typename VerificationWorkshop::basic_core;
		static constexpr bool default_verification_result = VerificationWorkshop::default_verification_result;

		//================================================================================

		struct core : basic_core
		{
			using basic_core::satisfies;

			//================================================================================

			template<template<typename> typename>
			[[nodiscard]] static constexpr bool satisfies() noexcept { return default_verification_result; }

		};

	};

	template<typename VerificationWorkshop>
		requires VerificationWorkshop::constraint::traversable_extent
	struct type_list_verification_extended_core<VerificationWorkshop>
	{
		using basic_core			= typename VerificationWorkshop::basic_core;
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

		struct core : basic_core
		{
			using basic_core::satisfies;

			//================================================================================

			template<template<typename> typename Verifier>
			[[nodiscard]] static constexpr bool satisfies()
			{
				return execute_verification< typename verification_executor::satisfies >
					(typename material_agent::template trait_predicate_solver<Verifier, probe_index>{});
			}

		};

	};

}
