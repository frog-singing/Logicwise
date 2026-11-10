// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/mode/traversal/instance/loop.h>
#include <cstddef> //用于 std::size_t
#include <optional> //用于 std::optional
#include <functional> //用于 std::invoke


//逻辑维度::细节
namespace logicwise::detail
{
	//模式::查询 mode::query================================================================================

	struct instance_query_loop
	{
		template<typename Arrangement, typename PredicateSolverType>
		static constexpr std::size_t count(typename Arrangement::extent_type extent,
			PredicateSolverType&& predicate_solver)
		{
			using IndexTraverserType = typename Arrangement::fast_index_traverser;

			std::size_t count{ 0 };

			instance_traversal_loop::execute<Arrangement, IndexTraverserType>(extent,
				[&] (auto&& index) {
				if (std::invoke(predicate_solver, index)) { ++count; }
			});

			return count;
		}

		template<typename Arrangement, typename PredicateSolverType>
		static constexpr auto find_first_index(typename Arrangement::extent_type extent,
			PredicateSolverType&& predicate_solver)
		{
			using IndexType = typename Arrangement::index_type;
			using IndexTraverserType = typename Arrangement::forward_index_traverser;

			std::optional<IndexType> found_index{};

			instance_traversal_loop::execute_until<Arrangement, IndexTraverserType>(extent,
				[&] (auto&& index) {
				if (std::invoke(predicate_solver, index))
				{
					found_index = index;
					return true;
				}
				return false;
			});

			return found_index;
		}

		template<typename Arrangement, typename PredicateSolverType>
		static constexpr auto find_last_index(typename Arrangement::extent_type extent,
			PredicateSolverType&& predicate_solver)
		{
			using IndexType = typename Arrangement::index_type;
			using IndexTraverserType = typename Arrangement::reverse_index_traverser;

			std::optional<IndexType> found_index{};

			instance_traversal_loop::execute_until<Arrangement, IndexTraverserType>(extent,
				[&] (auto&& index) {
				if (std::invoke(predicate_solver, index))
				{
					found_index = index;
					return true;
				}
				return false;
			});

			return found_index;
		}

	};

}
