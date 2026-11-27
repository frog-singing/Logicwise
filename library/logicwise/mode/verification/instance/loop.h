// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/mode/traversal/instance/loop.h>
#include <functional> //用于 std::invoke


//逻辑导向::细节
namespace logicwise::detail
{
	//模式::验证 mode::verification================================================================================

	struct instance_verification_loop
	{
		template<typename Quantifier, typename Arrangement, typename PredicateSolverType>
		static constexpr bool satisfies(typename Arrangement::extent_type extent,
			PredicateSolverType&& predicate_solver)
		{
			using IndexTraverserType = typename Arrangement::fast_index_traverser;

			typename Quantifier::solver quantifier_solver{};

			instance_traversal_loop::execute_until<Arrangement, IndexTraverserType>(extent,
				[&] (auto&& index) {
				if (quantifier_solver.solved()) { return true; }
				quantifier_solver.step(std::invoke(predicate_solver, index));
				return false;
			});

			return quantifier_solver.result();
		}

	};

}
