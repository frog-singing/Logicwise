// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/mode/traversal/template/loop.h>
#include <cstddef> //用于 std::size_t
#include <optional> //用于 std::optional


//逻辑维度::细节
namespace logicwise::detail
{
	//模式::查询 mode::query================================================================================

	struct template_query_loop
	{
		template<typename Arrangement, typename Arrangement::extent_type Extent, typename PredicateSolverType>
		static constexpr std::size_t count(PredicateSolverType&& predicate_solver)
		{
			using IndexTraverserType = typename Arrangement::fast_index_traverser;

			std::size_t count{ 0 };

			template_traversal_loop::execute<Arrangement, IndexTraverserType, Extent>
				([&] <auto Index> {
				if (predicate_solver.template operator() < Index > ()) { ++count; }
			});

			return count;
		}

		template<typename Arrangement, typename Arrangement::extent_type Extent, typename PredicateSolverType>
		static constexpr auto find_first_index(PredicateSolverType&& predicate_solver)
		{
			using IndexType = typename Arrangement::index_type;
			using IndexTraverserType = typename Arrangement::forward_index_traverser;

			std::optional<IndexType> found_index{};

			template_traversal_loop::execute_until<Arrangement, IndexTraverserType, Extent>
				([&] <auto Index> {
				if (predicate_solver.template operator() < Index > ())
				{
					found_index = Index;
					return true;
				}
				return false;
			});

			return found_index;
		}

		template<typename Arrangement, typename Arrangement::extent_type Extent, typename PredicateSolverType>
		static constexpr auto find_last_index(PredicateSolverType&& predicate_solver)
		{
			using IndexType = typename Arrangement::index_type;
			using IndexTraverserType = typename Arrangement::reverse_index_traverser;

			std::optional<IndexType> found_index{};

			template_traversal_loop::execute_until<Arrangement, IndexTraverserType, Extent>
				([&] <auto Index> {
				if (predicate_solver.template operator() < Index > ())
				{
					found_index = Index;
					return true;
				}
				return false;
			});

			return found_index;
		}

	};

}
