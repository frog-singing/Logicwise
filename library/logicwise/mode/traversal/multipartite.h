// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/exosuit.h>
#include <logicwise/external_detail/list.h>
#include <logicwise/external_detail/vector_like.h>
#include <logicwise/semantics/material/multipartite/type_list/traversal_protocol.h>
#include <logicwise/semantics/material/multipartite/value_list/traversal_protocol.h>

#include "template/workshop.h"
#include "instance/workshop.h"
#include <cstddef> //用于 std::size_t
#include <utility> //用于 std::forward


//逻辑维度::细节
namespace logicwise::detail
{
	//模式::遍历 mode::traversal================================================================================

	template<typename ModeOption, typename Arrangement>
	struct multipartite_traversal
	{
		template<typewise::List... WrapperInstance>
			requires (sizeof...(WrapperInstance) > 0)
		static constexpr auto among()
		{
			constexpr std::size_t Arity{ sizeof...(WrapperInstance) };
			using ContextArrangement = typename Arrangement::template arrangement<Arity>;

			using TraversalProtocol =
				multipartite_type_list_traversal_protocol<as_type_list<WrapperInstance>...>;

			return typename template_traversal_workshop<
				TraversalProtocol,
				ContextArrangement,
				typename ModeOption::template index_traverser<ContextArrangement>
			>::traversal{};
		}

		template<valuewise::List... WrapperInstance>
			requires (sizeof...(WrapperInstance) > 0)
		static constexpr auto among()
		{
			constexpr std::size_t Arity{ sizeof...(WrapperInstance) };
			using ContextArrangement = typename Arrangement::template arrangement<Arity>;

			using TraversalProtocol =
				multipartite_value_list_traversal_protocol<as_value_list<WrapperInstance>...>;

			return typename template_traversal_workshop<
				TraversalProtocol,
				ContextArrangement,
				typename ModeOption::template index_traverser<ContextArrangement>
			>::traversal{};
		}

		/*
		template<VectorLike... ContainerType>
			requires (sizeof...(ContainerType) > 0)
		static constexpr auto among(ContainerType&&... container)
		{
			explore_later<ContainerType...>();

			constexpr std::size_t Arity{ sizeof...(ContainerType) };
			using ContextArrangement = typename Arrangement::template arrangement<Arity>;

			using TraversalProtocol =
				multipartite_vector_like_container_traversal_protocol<ContainerType...>;

			return typename instance_traversal_workshop<
				TraversalProtocol,
				ContextArrangement,
				typename ModeOption::template index_traverser<ContextArrangement>
			>::traversal{ std::forward<ContainerType>(container)... };
		}
		*/

		template<typename... WrapperInstance>
		static constexpr auto among()
		{
			static_assert(dependent_false_v<WrapperInstance...>,
				"[logicwise] Error: Incompatible wrapper instance pack!\n"
				"Expected: a pack of pure type lists or a pack of pure value lists.");

			return false;
		}

		template<typename... ContainerType>
		static constexpr auto among(ContainerType&&...)
		{
			static_assert(dependent_false_v<ContainerType...>,
				"[logicwise] Error: Incompatible container pack!\n"
				"Expected: a pack of vector-like containers.");

			return false;
		}

		template<typename... Emptiness>
			requires (sizeof...(Emptiness) == 0)
		static constexpr auto among()
		{
			static_assert(dependent_false_v<Emptiness...>,
				"[logicwise] Error: Too few arguments!\n"
				"Expected: at least one argument (type list, value list, or vector-like container).");

			return false;
		}

		template<typewise::List WrapperInstanceBatch>
			requires (as_type_list<WrapperInstanceBatch>::size > 0) &&
		(as_type_list<WrapperInstanceBatch>::invoke([] <typename... WrapperInstance> {
			return (... && typewise::List<WrapperInstance>);
		}))
		static constexpr auto in_batch()
		{
			using Batch = as_type_list<WrapperInstanceBatch>;
			constexpr std::size_t Arity{ Batch::size };
			using ContextArrangement = typename Arrangement::template arrangement<Arity>;

			using TraversalProtocol =
				typename Batch::template transform<as_type_list>
				::template apply<multipartite_type_list_traversal_protocol>;

			return typename template_traversal_workshop<
				TraversalProtocol,
				ContextArrangement,
				typename ModeOption::template index_traverser<ContextArrangement>
			>::traversal{};
		}

		template<typewise::List WrapperInstanceBatch>
			requires (as_type_list<WrapperInstanceBatch>::size > 0) &&
		(as_type_list<WrapperInstanceBatch>::invoke([] <typename... WrapperInstance> {
			return (... && valuewise::List<WrapperInstance>);
		}))
		static constexpr auto in_batch()
		{
			using Batch = as_type_list<WrapperInstanceBatch>;
			constexpr std::size_t Arity{ Batch::size };
			using ContextArrangement = typename Arrangement::template arrangement<Arity>;

			using TraversalProtocol =
				typename Batch::template transform<as_value_list>
				::template apply<multipartite_value_list_traversal_protocol>;

			return typename template_traversal_workshop<
				TraversalProtocol,
				ContextArrangement,
				typename ModeOption::template index_traverser<ContextArrangement>
			>::traversal{};
		}

		template<typename WrapperInstanceBatch>
		static constexpr auto in_batch()
		{
			static_assert(dependent_false_v<WrapperInstanceBatch>,
				"[logicwise] Error: Incompatible wrapper instance batch!\n"
				"Expected: a batch of pure type lists or a batch of pure value lists.");

			return false;
		}

		template<typewise::List WrapperInstanceBatch>
			requires (as_type_list<WrapperInstanceBatch>::size == 0)
		static constexpr auto in_batch()
		{
			static_assert(dependent_false_v<WrapperInstanceBatch>,
				"[logicwise] Error: Too few wrapper instances in batch!\n"
				"Expected: a batch of at least one wrapper instance (type list or value list).");

			return false;
		}

		template<typename ContainerBatchType>
		static constexpr auto in_batch(ContainerBatchType&&)
		{
			static_assert(dependent_false_v<ContainerBatchType>,
				"[logicwise] Container batch not supported.\n"
				"Hint: use 'among(c1, c2, c3, ...)' to pass containers elementwise instead.");

			return false;
		}

	};

}
