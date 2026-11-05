// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <functional> //用于 std::invoke


//逻辑维度::细节
namespace logicwise::detail
{
	//模式::遍历 mode::traversal================================================================================

	struct instance_traversal_loop
	{
		template<typename Arrangement, typename IndexTraverserType, typename OperationExecutorType>
		static constexpr void execute(typename Arrangement::extent_type extent,
			OperationExecutorType&& operation_executor)
		{
			IndexTraverserType index_traverser{ extent };

			while (!index_traverser.done())
			{
				std::invoke(operation_executor, index_traverser.state());
				index_traverser.step();
			}
		}

		template<typename Arrangement, typename IndexTraverserType, typename PredicateSolverType>
		static constexpr void execute_until(typename Arrangement::extent_type extent,
			PredicateSolverType&& predicate_solver)
		{
			IndexTraverserType index_traverser{ extent };

			while (!index_traverser.done())
			{
				if (std::invoke(predicate_solver, index_traverser.state())) { return; }
				index_traverser.step();
			}
		}

		template<typename Arrangement, typename IndexTraverserType, typename PredicateSolverType>
		static constexpr void execute_while(typename Arrangement::extent_type extent,
			PredicateSolverType&& predicate_solver)
		{
			IndexTraverserType index_traverser{ extent };

			while (!index_traverser.done())
			{
				if (!std::invoke(predicate_solver, index_traverser.state())) { return; }
				index_traverser.step();
			}
		}

	};

}
