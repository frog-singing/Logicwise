// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/exosuit.h>
#include "label.h"
#include "multi_wrapper.h"


//逻辑导向::细节
namespace logicwise::detail
{
	//物料::报错器 material::error reporter================================================================================

	template<typename MaterialAgent>
	struct multi_type_list_error_reporter
	{
		using index_type = typename MaterialAgent::index_type;

		using ExpectedIndexType = expected_index_type<index_type>;
		using ContextIndexType = context_index_type<index_type>;
		using ContextArity = context_arity<MaterialAgent::arity>;

		template<
			auto Index,
			typename ExpectedIndexType = ExpectedIndexType,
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

			template<typename Predicate, typename ContextArity = ContextArity>
			static constexpr void incompatible_non_capturing_predicate(ContextArity = {})
			{
				static_assert(typewise::error_context<ContextArity, Predicate>,
					"[logicwise] Error: Incompatible predicate signature!\n"
					"Expected non-capturing lambda: [] <typename... Type>() -> bool { ... }\n"
					"  where sizeof...(Type) == arity");
			}

			template<typename PredicateType, typename ContextArity = ContextArity>
			static constexpr void incompatible_predicate(ContextArity = {})
			{
				static_assert(typewise::error_context<ContextArity, PredicateType>,
					"[logicwise] Error: Incompatible predicate signature!\n"
					"Expected: [] <typename... Type>() -> bool { ... }\n"
					"  where sizeof...(Type) == arity");
			}

			template<typename VerifierType, typename ContextArity = ContextArity>
			static constexpr void incompatible_verifier(ContextArity = {})
			{
				static_assert(typewise::error_context<ContextArity, VerifierType>,
					"[logicwise] Error: Incompatible verifier signature!\n"
					"Expected: [] <typename... Type>() -> bool { ... }\n"
					"  where sizeof...(Type) == arity");
			}

			//操作 operation--------------------------------------------------------------------------------

			template<typename OperationType, typename ContextArity = ContextArity>
			static constexpr void incompatible_operation(ContextArity = {})
			{
				static_assert(typewise::error_context<ContextArity, OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [&] <typename... Type>() { ... }\n"
					"  where sizeof...(Type) == arity");
			}

			template<typename OperationType, typename ContextArity = ContextArity>
			static constexpr void incompatible_predicate_operation(ContextArity = {})
			{
				static_assert(typewise::error_context<ContextArity, OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [&] <typename... Type>() -> bool { ... }\n"
					"  where sizeof...(Type) == arity");
			}

			//映射 mapping--------------------------------------------------------------------------------

			template<typename Mapping, typename ContextArity = ContextArity>
			static constexpr void incompatible_to_type_mapping(ContextArity = {})
			{
				static_assert(typewise::error_context<ContextArity, Mapping>,
					"[logicwise] Error: Incompatible mapping signature!\n"
					"Expected non-capturing lambda: [] <typename... Type>()\n"
					"{ ... return std::type_identity<TargetType>{}; }\n"
					"  where sizeof...(Type) == arity");
			}

			template<typename Mapping, typename ContextArity = ContextArity>
			static constexpr void incompatible_to_value_mapping(ContextArity = {})
			{
				static_assert(typewise::error_context<ContextArity, Mapping>,
					"[logicwise] Error: Incompatible mapping signature!\n"
					"Expected non-capturing lambda: [] <typename... Type>()\n"
					"{ ... return TargetValue; }\n"
					"  where sizeof...(Type) == arity");
			}

			template<typename MappingType, typename ContextArity = ContextArity>
			static constexpr void incompatible_to_instance_mapping(ContextArity = {})
			{
				static_assert(typewise::error_context<ContextArity, MappingType>,
					"[logicwise] Error: Incompatible mapping signature!\n"
					"Expected: [] <typename... Type>()\n"
					"{ ... return target_instance; }\n"
					"  where sizeof...(Type) == arity");
			}

			//组合子 combinator--------------------------------------------------------------------------------

			template<typename Combinator, typename ContextArity = ContextArity>
			static constexpr void incompatible_to_type_combinator(ContextArity = {})
			{
				unable_to_initiate_fold<Combinator>();

				static_assert(typewise::error_context<ContextArity, Combinator>,
					"[logicwise] Error: Incompatible combinator signature!\n"
					"Expected non-capturing lambda: [] <typename Accumulator, typename... Type>()\n"
					"{ ... return std::type_identity<NextAccumulator>{}; }\n"
					"  where sizeof...(Type) == arity");
			}

			template<typename Combinator, typename ContextArity = ContextArity>
			static constexpr void incompatible_to_value_combinator(ContextArity = {})
			{
				unable_to_initiate_fold<Combinator>();

				static_assert(typewise::error_context<ContextArity, Combinator>,
					"[logicwise] Error: Incompatible combinator signature!\n"
					"Expected non-capturing lambda: [] <auto Accumulator, typename... Type>()\n"
					"{ ... return NextAccumulator; }\n"
					"  where sizeof...(Type) == arity");
			}

			template<typename CombinatorType, typename ContextArity = ContextArity>
			static constexpr void incompatible_to_instance_combinator(ContextArity = {})
			{
				unable_to_initiate_fold<CombinatorType>();

				static_assert(typewise::error_context<ContextArity, CombinatorType>,
					"[logicwise] Error: Incompatible combinator signature!\n"
					"Expected: [] <typename... Type>(auto&& accumulator)\n"
					"{ ... return next_accumulator; }\n"
					"  where sizeof...(Type) == arity");
			}

			//同质关系 homogeneous relation--------------------------------------------------------------------------------

			template<typename AcyclicRelation, typename ContextArity = ContextArity>
			static constexpr void incompatible_non_capturing_acyclic_relation(ContextArity = {})
			{
				static_assert(typewise::error_context<ContextArity, AcyclicRelation>,
					"[logicwise] Error: Incompatible acyclic relation signature!\n"
					"Expected non-capturing lambda: [] <typename... Type>() -> bool { ... }\n"
					"  where sizeof...(Type) == 2 * arity and (Type...) expands to (LHS..., RHS...)");
			}

			template<typename EquivalenceRelation, typename ContextArity = ContextArity>
			static constexpr void incompatible_non_capturing_equivalence_relation(ContextArity = {})
			{
				static_assert(typewise::error_context<ContextArity, EquivalenceRelation>,
					"[logicwise] Error: Incompatible equivalence relation signature!\n"
					"Expected non-capturing lambda: [] <typename... Type>() -> bool { ... }\n"
					"  where sizeof...(Type) == 2 * arity and (Type...) expands to (LHS..., RHS...)");
			}

			template<typename StrictWeakOrder, typename ContextArity = ContextArity>
			static constexpr void incompatible_non_capturing_strict_weak_order(ContextArity = {})
			{
				static_assert(typewise::error_context<ContextArity, StrictWeakOrder>,
					"[logicwise] Error: Incompatible strict weak order signature!\n"
					"Expected non-capturing lambda: [] <typename... Type>() -> bool { ... }\n"
					"  where sizeof...(Type) == 2 * arity and (Type...) expands to (LHS..., RHS...)");
			}

			template<typename PartialWeakOrder, typename ContextArity = ContextArity>
			static constexpr void incompatible_non_capturing_partial_weak_order(ContextArity = {})
			{
				static_assert(typewise::error_context<ContextArity, PartialWeakOrder>,
					"[logicwise] Error: Incompatible partial weak order signature!\n"
					"Expected non-capturing lambda: [] <typename... Type>() -> bool { ... }\n"
					"  where sizeof...(Type) == 2 * arity and (Type...) expands to (LHS..., RHS...)");
			}

			template<typename StrictPartialOrder, typename ContextArity = ContextArity>
			static constexpr void incompatible_non_capturing_strict_partial_order(ContextArity = {})
			{
				static_assert(typewise::error_context<ContextArity, StrictPartialOrder>,
					"[logicwise] Error: Incompatible strict partial order signature!\n"
					"Expected non-capturing lambda: [] <typename... Type>() -> bool { ... }\n"
					"  where sizeof...(Type) == 2 * arity and (Type...) expands to (LHS..., RHS...)");
			}

			template<typename PartialPartialOrder, typename ContextArity = ContextArity>
			static constexpr void incompatible_non_capturing_partial_partial_order(ContextArity = {})
			{
				static_assert(typewise::error_context<ContextArity, PartialPartialOrder>,
					"[logicwise] Error: Incompatible partial partial order signature!\n"
					"Expected non-capturing lambda: [] <typename... Type>() -> bool { ... }\n"
					"  where sizeof...(Type) == 2 * arity and (Type...) expands to (LHS..., RHS...)");
			}

		};

		struct elementwise_with_index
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
					"Expected non-capturing lambda: [] <auto Index, typename... Type>() -> bool { ... }\n"
					"  where sizeof...(Type) == arity");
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
					"Expected: [&] <auto Index, typename... Type>() { ... }\n"
					"  where sizeof...(Type) == arity");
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
					"Expected: [&] <auto Index, typename... Type>() -> bool { ... }\n"
					"  where sizeof...(Type) == arity");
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
					"Expected non-capturing lambda: [] <auto Index, typename Accumulator, typename... Type>()\n"
					"{ ... return std::type_identity<NextAccumulator>{}; }\n"
					"  where sizeof...(Type) == arity");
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
					"Expected non-capturing lambda: [] <auto Index, auto Accumulator, typename... Type>()\n"
					"{ ... return NextAccumulator; }\n"
					"  where sizeof...(Type) == arity");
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
					"Expected: [] <auto Index, typename... Type>(auto&& accumulator)\n"
					"{ ... return next_accumulator; }\n"
					"  where sizeof...(Type) == arity");
			}

		};

		using rangewise =
			typename multi_wrapper_error_reporter<MaterialAgent>::rangewise;

		using rangewise_with_index =
			typename multi_wrapper_error_reporter<MaterialAgent>::rangewise_with_index;

	};

}
