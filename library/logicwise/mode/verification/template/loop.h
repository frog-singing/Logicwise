// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/mode/traversal/template/loop.h>


//逻辑导向::细节
namespace logicwise::detail
{
	//模式::验证 mode::verification================================================================================

	struct template_verification_loop
	{
		template<typename Quantifier, typename Arrangement, typename Arrangement::extent_type Extent,
			typename PredicateSolverType>
		static constexpr bool satisfies(PredicateSolverType&& predicate_solver)
		{
			using IndexTraverserType = typename Arrangement::fast_index_traverser;

			typename Quantifier::solver quantifier_solver{};

			template_traversal_loop::execute_until<Arrangement, IndexTraverserType, Extent>
				([&] <auto Index> {
				if (quantifier_solver.solved()) { return true; }
				quantifier_solver.step(predicate_solver.template operator() < Index > ());
				return false;
			});

			return quantifier_solver.result();
		}

	};

}
