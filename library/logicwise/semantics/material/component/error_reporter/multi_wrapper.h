// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/exosuit.h>
#include "label.h"


//逻辑导向::细节
namespace logicwise::detail
{
	//物料::报错器 material::error reporter================================================================================

	template<typename MaterialAgent>
	struct multi_wrapper_error_reporter
	{
		using ContextIndexType = context_index_type<typename MaterialAgent::index_type>;
		using ContextArity = context_arity<MaterialAgent::arity>;

		template<typename InitialAccumulatorOrCombinator>
		static constexpr void unable_to_initiate_fold()
		{
			static_assert(typewise::error_context<InitialAccumulatorOrCombinator>,
				"[logicwise] Error: Unable to initiate fold!\n"
				"Check initial accumulator and combinator.");
		}

		struct rangewise
		{
			//谓词 predicate--------------------------------------------------------------------------------

			template<typename Predicate, typename ContextArity = ContextArity>
			static constexpr void incompatible_non_capturing_predicate(ContextArity = {})
			{
				static_assert(typewise::error_context<ContextArity, Predicate>,
					"[logicwise] Error: Incompatible predicate signature!\n"
					"Expected non-capturing lambda: [] <auto View>() -> bool { ... }");
			}

			template<typename PredicateType, typename ContextArity = ContextArity>
			static constexpr void incompatible_predicate(ContextArity = {})
			{
				static_assert(typewise::error_context<ContextArity, PredicateType>,
					"[logicwise] Error: Incompatible predicate signature!\n"
					"Expected: [] <auto View>() -> bool { ... }");
			}

			template<typename VerifierType, typename ContextArity = ContextArity>
			static constexpr void incompatible_verifier(ContextArity = {})
			{
				static_assert(typewise::error_context<ContextArity, VerifierType>,
					"[logicwise] Error: Incompatible verifier signature!\n"
					"Expected: [] <auto View>() -> bool { ... }");
			}

			//操作 operation--------------------------------------------------------------------------------

			template<typename OperationType, typename ContextArity = ContextArity>
			static constexpr void incompatible_operation(ContextArity = {})
			{
				static_assert(typewise::error_context<ContextArity, OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [&] <auto View>() { ... }");
			}

			template<typename OperationType, typename ContextArity = ContextArity>
			static constexpr void incompatible_predicate_operation(ContextArity = {})
			{
				static_assert(typewise::error_context<ContextArity, OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [&] <auto View>() -> bool { ... }");
			}

			//映射 mapping--------------------------------------------------------------------------------

			template<typename Mapping, typename ContextArity = ContextArity>
			static constexpr void incompatible_to_type_mapping(ContextArity = {})
			{
				static_assert(typewise::error_context<ContextArity, Mapping>,
					"[logicwise] Error: Incompatible mapping signature!\n"
					"Expected non-capturing lambda: [] <auto View>()\n"
					"{ ... return std::type_identity<TargetType>{}; }");
			}

			template<typename Mapping, typename ContextArity = ContextArity>
			static constexpr void incompatible_to_value_mapping(ContextArity = {})
			{
				static_assert(typewise::error_context<ContextArity, Mapping>,
					"[logicwise] Error: Incompatible mapping signature!\n"
					"Expected non-capturing lambda: [] <auto View>()\n"
					"{ ... return TargetValue; }");
			}

			template<typename MappingType, typename ContextArity = ContextArity>
			static constexpr void incompatible_to_instance_mapping(ContextArity = {})
			{
				static_assert(typewise::error_context<ContextArity, MappingType>,
					"[logicwise] Error: Incompatible mapping signature!\n"
					"Expected: [] <auto View>()\n"
					"{ ... return target_instance; }");
			}

			//组合子 combinator--------------------------------------------------------------------------------

			template<typename Combinator, typename ContextArity = ContextArity>
			static constexpr void incompatible_to_type_combinator(ContextArity = {})
			{
				unable_to_initiate_fold<Combinator>();

				static_assert(typewise::error_context<ContextArity, Combinator>,
					"[logicwise] Error: Incompatible combinator signature!\n"
					"Expected non-capturing lambda: [] <typename Accumulator, auto View>()\n"
					"{ ... return std::type_identity<NextAccumulator>{}; }");
			}

			template<typename Combinator, typename ContextArity = ContextArity>
			static constexpr void incompatible_to_value_combinator(ContextArity = {})
			{
				unable_to_initiate_fold<Combinator>();

				static_assert(typewise::error_context<ContextArity, Combinator>,
					"[logicwise] Error: Incompatible combinator signature!\n"
					"Expected non-capturing lambda: [] <auto Accumulator, auto View>()\n"
					"{ ... return NextAccumulator; }");
			}

			template<typename CombinatorType, typename ContextArity = ContextArity>
			static constexpr void incompatible_to_instance_combinator(ContextArity = {})
			{
				unable_to_initiate_fold<CombinatorType>();

				static_assert(typewise::error_context<ContextArity, CombinatorType>,
					"[logicwise] Error: Incompatible combinator signature!\n"
					"Expected: [] <auto View>(auto&& accumulator)\n"
					"{ ... return next_accumulator; }");
			}

			//同质关系 homogeneous relation--------------------------------------------------------------------------------

			template<typename AcyclicRelation, typename ContextArity = ContextArity>
			static constexpr void incompatible_non_capturing_acyclic_relation(ContextArity = {})
			{
				static_assert(typewise::error_context<ContextArity, AcyclicRelation>,
					"[logicwise] Error: Incompatible acyclic relation signature!\n"
					"Expected non-capturing lambda: [] <auto LeftView, auto RightView>() -> bool { ... }");
			}

			template<typename EquivalenceRelation, typename ContextArity = ContextArity>
			static constexpr void incompatible_non_capturing_equivalence_relation(ContextArity = {})
			{
				static_assert(typewise::error_context<ContextArity, EquivalenceRelation>,
					"[logicwise] Error: Incompatible equivalence relation signature!\n"
					"Expected non-capturing lambda: [] <auto LeftView, auto RightView>() -> bool { ... }");
			}

			template<typename StrictWeakOrder, typename ContextArity = ContextArity>
			static constexpr void incompatible_non_capturing_strict_weak_order(ContextArity = {})
			{
				static_assert(typewise::error_context<ContextArity, StrictWeakOrder>,
					"[logicwise] Error: Incompatible strict weak order signature!\n"
					"Expected non-capturing lambda: [] <auto LeftView, auto RightView>() -> bool { ... }");
			}

			template<typename PartialWeakOrder, typename ContextArity = ContextArity>
			static constexpr void incompatible_non_capturing_partial_weak_order(ContextArity = {})
			{
				static_assert(typewise::error_context<ContextArity, PartialWeakOrder>,
					"[logicwise] Error: Incompatible partial weak order signature!\n"
					"Expected non-capturing lambda: [] <auto LeftView, auto RightView>() -> bool { ... }");
			}

			template<typename StrictPartialOrder, typename ContextArity = ContextArity>
			static constexpr void incompatible_non_capturing_strict_partial_order(ContextArity = {})
			{
				static_assert(typewise::error_context<ContextArity, StrictPartialOrder>,
					"[logicwise] Error: Incompatible strict partial order signature!\n"
					"Expected non-capturing lambda: [] <auto LeftView, auto RightView>() -> bool { ... }");
			}

			template<typename PartialPartialOrder, typename ContextArity = ContextArity>
			static constexpr void incompatible_non_capturing_partial_partial_order(ContextArity = {})
			{
				static_assert(typewise::error_context<ContextArity, PartialPartialOrder>,
					"[logicwise] Error: Incompatible partial partial order signature!\n"
					"Expected non-capturing lambda: [] <auto LeftView, auto RightView>() -> bool { ... }");
			}

		};

		struct rangewise_with_index
		{
			//谓词 predicate--------------------------------------------------------------------------------

			template<
				typename Predicate,
				typename ContextIndexType = ContextIndexType,
				typename ContextArity = ContextArity
			>
			static constexpr void incompatible_non_capturing_predicate(ContextIndexType = {}, ContextArity = {})
			{
				static_assert(typewise::error_context<ContextIndexType, ContextArity, Predicate>,
					"[logicwise] Error: Incompatible predicate signature!\n"
					"Expected non-capturing lambda: [] <auto Index, auto View>() -> bool { ... }");
			}

			//操作 operation--------------------------------------------------------------------------------

			template<
				typename OperationType,
				typename ContextIndexType = ContextIndexType,
				typename ContextArity = ContextArity
			>
			static constexpr void incompatible_operation(ContextIndexType = {}, ContextArity = {})
			{
				static_assert(typewise::error_context<ContextIndexType, ContextArity, OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [&] <auto Index, auto View>() { ... }");
			}

			template<
				typename OperationType,
				typename ContextIndexType = ContextIndexType,
				typename ContextArity = ContextArity
			>
			static constexpr void incompatible_predicate_operation(ContextIndexType = {}, ContextArity = {})
			{
				static_assert(typewise::error_context<ContextIndexType, ContextArity, OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [&] <auto Index, auto View>() -> bool { ... }");
			}

			//组合子 combinator--------------------------------------------------------------------------------

			template<
				typename Combinator,
				typename ContextIndexType = ContextIndexType,
				typename ContextArity = ContextArity
			>
			static constexpr void incompatible_to_type_combinator(ContextIndexType = {}, ContextArity = {})
			{
				unable_to_initiate_fold<Combinator>();

				static_assert(typewise::error_context<ContextIndexType, ContextArity, Combinator>,
					"[logicwise] Error: Incompatible combinator signature!\n"
					"Expected non-capturing lambda: [] <auto Index, typename Accumulator, auto View>()\n"
					"{ ... return std::type_identity<NextAccumulator>{}; }");
			}

			template<
				typename Combinator,
				typename ContextIndexType = ContextIndexType,
				typename ContextArity = ContextArity
			>
			static constexpr void incompatible_to_value_combinator(ContextIndexType = {}, ContextArity = {})
			{
				unable_to_initiate_fold<Combinator>();

				static_assert(typewise::error_context<ContextIndexType, ContextArity, Combinator>,
					"[logicwise] Error: Incompatible combinator signature!\n"
					"Expected non-capturing lambda: [] <auto Index, auto Accumulator, auto View>()\n"
					"{ ... return NextAccumulator; }");
			}

			template<
				typename CombinatorType,
				typename ContextIndexType = ContextIndexType,
				typename ContextArity = ContextArity
			>
			static constexpr void incompatible_to_instance_combinator(ContextIndexType = {}, ContextArity = {})
			{
				unable_to_initiate_fold<CombinatorType>();

				static_assert(typewise::error_context<ContextIndexType, ContextArity, CombinatorType>,
					"[logicwise] Error: Incompatible combinator signature!\n"
					"Expected: [] <auto Index, auto View>(auto&& accumulator)\n"
					"{ ... return next_accumulator; }");
			}

		};

	};

}
