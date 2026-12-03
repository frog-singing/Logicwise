// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/exosuit.h>
#include <logicwise/semantics/material/component/error_reporter/label.h>
#include <cstddef> //用于 std::size_t


//逻辑导向::细节
namespace logicwise::detail
{
	//语义::物料 semantics::material================================================================================

	struct type_list_error_reporter
	{
		template<
			auto Index,
			typename ExpectedIndexType = expected_index_type<std::size_t>,
			typename CurrentIndex = current_index<Index>
		>
		static constexpr void incompatible_index(ExpectedIndexType = {}, CurrentIndex = {})
		{
			static_assert(typewise::error_context<ExpectedIndexType, CurrentIndex>,
				"[logicwise] Error: Incompatible index type!\n"
				"Expected: index of a compatible type or braced-init-list '{ ... }'.");
		}

		template<typename InitialAccumulatorOrCombinator>
		static constexpr void unable_to_initiate_fold()
		{
			static_assert(typewise::error_context<InitialAccumulatorOrCombinator>,
				"[logicwise] Error: Unable to initiate fold!\n"
				"Check initial accumulator and combinator.");
		}

		struct elementwise
		{
			//谓词 predicate--------------------------------------------------------------------------------

			template<typename Predicate>
			static constexpr void incompatible_non_capturing_predicate()
			{
				static_assert(typewise::error_context<Predicate>,
					"[logicwise] Error: Incompatible predicate signature!\n"
					"Expected non-capturing lambda: [] <typename Type>() -> bool { ... }");
			}

			template<typename PredicateType>
			static constexpr void incompatible_predicate()
			{
				static_assert(typewise::error_context<PredicateType>,
					"[logicwise] Error: Incompatible predicate signature!\n"
					"Expected: [] <typename Type>() -> bool { ... }");
			}

			template<typename VerifierType>
			static constexpr void incompatible_verifier()
			{
				static_assert(typewise::error_context<VerifierType>,
					"[logicwise] Error: Incompatible verifier signature!\n"
					"Expected: [] <typename Type>() -> bool { ... }");
			}

			//操作 operation--------------------------------------------------------------------------------
			
			template<typename OperationType>
			static constexpr void incompatible_operation()
			{
				static_assert(typewise::error_context<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [&] <typename Type>() { ... }");
			}

			template<typename OperationType>
			static constexpr void incompatible_predicate_operation()
			{
				static_assert(typewise::error_context<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [&] <typename Type>() -> bool { ... }");
			}

			//映射 mapping--------------------------------------------------------------------------------

			template<typename Mapping>
			static constexpr void incompatible_to_type_mapping()
			{
				static_assert(typewise::error_context<Mapping>,
					"[logicwise] Error: Incompatible mapping signature!\n"
					"Expected non-capturing lambda: [] <typename Type>()\n"
					"{ ... return std::type_identity<TargetType>{}; }");
			}

			template<typename Mapping>
			static constexpr void incompatible_to_value_mapping()
			{
				static_assert(typewise::error_context<Mapping>,
					"[logicwise] Error: Incompatible mapping signature!\n"
					"Expected non-capturing lambda: [] <typename Type>()\n"
					"{ ... return TargetValue; }");
			}

			template<typename MappingType>
			static constexpr void incompatible_to_instance_mapping()
			{
				static_assert(typewise::error_context<MappingType>,
					"[logicwise] Error: Incompatible mapping signature!\n"
					"Expected: [] <typename Type>()\n"
					"{ ... return target_instance; }");
			}

			//组合子 combinator--------------------------------------------------------------------------------

			template<typename Combinator>
			static constexpr void incompatible_to_type_combinator()
			{
				unable_to_initiate_fold<Combinator>();

				static_assert(typewise::error_context<Combinator>,
					"[logicwise] Error: Incompatible combinator signature!\n"
					"Expected non-capturing lambda: [] <typename Accumulator, typename Type>()\n"
					"{ ... return std::type_identity<NextAccumulator>{}; }");
			}

			template<typename Combinator>
			static constexpr void incompatible_to_value_combinator()
			{
				unable_to_initiate_fold<Combinator>();

				static_assert(typewise::error_context<Combinator>,
					"[logicwise] Error: Incompatible combinator signature!\n"
					"Expected non-capturing lambda: [] <auto Accumulator, typename Type>()\n"
					"{ ... return NextAccumulator; }");
			}

			template<typename CombinatorType>
			static constexpr void incompatible_to_instance_combinator()
			{
				unable_to_initiate_fold<CombinatorType>();

				static_assert(typewise::error_context<CombinatorType>,
					"[logicwise] Error: Incompatible combinator signature!\n"
					"Expected: [] <typename Type>(auto&& accumulator)\n"
					"{ ... return next_accumulator; }");
			}

			//同质关系 homogeneous relation--------------------------------------------------------------------------------

			template<typename AcyclicRelation>
			static constexpr void incompatible_non_capturing_acyclic_relation()
			{
				static_assert(typewise::error_context<AcyclicRelation>,
					"[logicwise] Error: Incompatible acyclic relation signature!\n"
					"Expected non-capturing lambda: [] <typename LeftType, typename RightType>() -> bool { ... }");
			}

			template<typename EquivalenceRelation>
			static constexpr void incompatible_non_capturing_equivalence_relation()
			{
				static_assert(typewise::error_context<EquivalenceRelation>,
					"[logicwise] Error: Incompatible equivalence relation signature!\n"
					"Expected non-capturing lambda: [] <typename LeftType, typename RightType>() -> bool { ... }");
			}

			template<typename StrictWeakOrder>
			static constexpr void incompatible_non_capturing_strict_weak_order()
			{
				static_assert(typewise::error_context<StrictWeakOrder>,
					"[logicwise] Error: Incompatible strict weak order signature!\n"
					"Expected non-capturing lambda: [] <typename LeftType, typename RightType>() -> bool { ... }");
			}

			template<typename PartialWeakOrder>
			static constexpr void incompatible_non_capturing_partial_weak_order()
			{
				static_assert(typewise::error_context<PartialWeakOrder>,
					"[logicwise] Error: Incompatible partial weak order signature!\n"
					"Expected non-capturing lambda: [] <typename LeftType, typename RightType>() -> bool { ... }");
			}

			template<typename StrictPartialOrder>
			static constexpr void incompatible_non_capturing_strict_partial_order()
			{
				static_assert(typewise::error_context<StrictPartialOrder>,
					"[logicwise] Error: Incompatible strict partial order signature!\n"
					"Expected non-capturing lambda: [] <typename LeftType, typename RightType>() -> bool { ... }");
			}

			template<typename PartialPartialOrder>
			static constexpr void incompatible_non_capturing_partial_partial_order()
			{
				static_assert(typewise::error_context<PartialPartialOrder>,
					"[logicwise] Error: Incompatible partial partial order signature!\n"
					"Expected non-capturing lambda: [] <typename LeftType, typename RightType>() -> bool { ... }");
			}

		};

		struct elementwise_with_index
		{
			//谓词 predicate--------------------------------------------------------------------------------

			template<
				typename Predicate,
				typename ContextIndexType = context_index_type<std::size_t>
			>
			static constexpr void incompatible_non_capturing_predicate(ContextIndexType = {})
			{
				static_assert(typewise::error_context<ContextIndexType, Predicate>,
					"[logicwise] Error: Incompatible predicate signature!\n"
					"Expected non-capturing lambda: [] <auto Index, typename Type>() -> bool { ... }");
			}

			//操作 operation--------------------------------------------------------------------------------

			template<
				typename OperationType,
				typename ContextIndexType = context_index_type<std::size_t>
			>
			static constexpr void incompatible_operation(ContextIndexType = {})
			{
				static_assert(typewise::error_context<ContextIndexType, OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [&] <auto Index, typename Type>() { ... }");
			}

			template<
				typename OperationType,
				typename ContextIndexType = context_index_type<std::size_t>
			>
			static constexpr void incompatible_predicate_operation(ContextIndexType = {})
			{
				static_assert(typewise::error_context<ContextIndexType, OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [&] <auto Index, typename Type>() -> bool { ... }");
			}

			//组合子 combinator--------------------------------------------------------------------------------

			template<
				typename Combinator,
				typename ContextIndexType = context_index_type<std::size_t>
			>
			static constexpr void incompatible_to_type_combinator(ContextIndexType = {})
			{
				unable_to_initiate_fold<Combinator>();

				static_assert(typewise::error_context<ContextIndexType, Combinator>,
					"[logicwise] Error: Incompatible combinator signature!\n"
					"Expected non-capturing lambda: [] <auto Index, typename Accumulator, typename Type>()\n"
					"{ ... return std::type_identity<NextAccumulator>{}; }");
			}

			template<
				typename Combinator,
				typename ContextIndexType = context_index_type<std::size_t>
			>
			static constexpr void incompatible_to_value_combinator(ContextIndexType = {})
			{
				unable_to_initiate_fold<Combinator>();

				static_assert(typewise::error_context<ContextIndexType, Combinator>,
					"[logicwise] Error: Incompatible combinator signature!\n"
					"Expected non-capturing lambda: [] <auto Index, auto Accumulator, typename Type>()\n"
					"{ ... return NextAccumulator; }");
			}

			template<
				typename CombinatorType,
				typename ContextIndexType = context_index_type<std::size_t>
			>
			static constexpr void incompatible_to_instance_combinator(ContextIndexType = {})
			{
				unable_to_initiate_fold<CombinatorType>();

				static_assert(typewise::error_context<ContextIndexType, CombinatorType>,
					"[logicwise] Error: Incompatible combinator signature!\n"
					"Expected: [] <auto Index, typename Type>(auto&& accumulator)\n"
					"{ ... return next_accumulator; }");
			}

		};

	};

}
