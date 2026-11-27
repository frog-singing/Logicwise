// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <version> //用于 __cpp_expansion_statements (C++26)，C++20标准
#include <logicwise/external_detail/cxx_standard.h>

#include <logicwise/index/index_sequencer.h>


//逻辑导向::细节
namespace logicwise::detail
{
	//模式::遍历 mode::traversal================================================================================

	struct template_traversal_loop
	{
		template<typename Arrangement, typename IndexTraverserType, typename Arrangement::extent_type Extent,
			typename OperationExecutorType>
		static constexpr void execute(OperationExecutorType&& operation_executor)
		{
			using IndexSequencer = index_sequencer<Arrangement, IndexTraverserType, Extent>;

#if defined(__cpp_expansion_statements) && LOGICWISE_CXX_STANDARD >= LOGICWISE_CXX_26
			//C++26
			static constexpr auto index_array = IndexSequencer::generate_index_array();

			template for (constexpr auto Index : index_array)
			{
				operation_executor.template operator() < Index > ();
			}
#else
			//C++20
			using index_sequence = typename IndexSequencer::index_sequence;

			index_sequence::invoke([&] <auto... Index> {
				(..., operation_executor.template operator() < Index > ());
			});
#endif
		}

		template<typename Arrangement, typename IndexTraverserType, typename Arrangement::extent_type Extent,
			typename PredicateSolverType>
		static constexpr void execute_until(PredicateSolverType&& predicate_solver)
		{
			using IndexSequencer = index_sequencer<Arrangement, IndexTraverserType, Extent>;

#if defined(__cpp_expansion_statements) && LOGICWISE_CXX_STANDARD >= LOGICWISE_CXX_26
			//C++26
			static constexpr auto index_array = IndexSequencer::generate_index_array();

			template for (constexpr auto Index : index_array)
			{
				if (predicate_solver.template operator() < Index > ()) { return; }
			}
#else
			//C++20
			using index_sequence = typename IndexSequencer::index_sequence;

			index_sequence::invoke([&] <auto... Index> {
				(... || predicate_solver.template operator() < Index > ());
			});
#endif
		}

		template<typename Arrangement, typename IndexTraverserType, typename Arrangement::extent_type Extent,
			typename PredicateSolverType>
		static constexpr void execute_while(PredicateSolverType&& predicate_solver)
		{
			using IndexSequencer = index_sequencer<Arrangement, IndexTraverserType, Extent>;

#if defined(__cpp_expansion_statements) && LOGICWISE_CXX_STANDARD >= LOGICWISE_CXX_26
			//C++26
			static constexpr auto index_array = IndexSequencer::generate_index_array();

			template for (constexpr auto Index : index_array)
			{
				if (!predicate_solver.template operator() < Index > ()) { return; }
			}
#else
			//C++20
			using index_sequence = typename IndexSequencer::index_sequence;

			index_sequence::invoke([&] <auto... Index> {
				(... && predicate_solver.template operator() < Index > ());
			});
#endif
		}

	};

}
