// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/exosuit.h>
#include <logicwise/external_detail/list.h>
#include <logicwise/external_detail/vector_like.h>
#include <logicwise/semantics/list_batch.h>
#include <logicwise/semantics/material/multipartite/virtual/type_list/traversal_protocol.h>
#include <logicwise/semantics/material/multipartite/virtual/value_list/traversal_protocol.h>

#include "template/workshop.h"
#include "instance/workshop.h"
#include <cstddef> //用于 std::size_t
#include <utility> //用于 std::forward


//逻辑导向::细节
namespace logicwise::detail
{
	//模式::遍历 mode::traversal================================================================================

	struct virtual_multipartite_traversal_material_inlet
	{
		template<typename ModeOption, typename Arrangement,
			template<std::size_t Arity> typename Translation>
		struct [[nodiscard]] typewise
		{
			template<detail::typewise::List... WrapperInstance>
			static constexpr auto among()
			{
				constexpr std::size_t Arity{ sizeof...(WrapperInstance) };
				using ContextArrangement = typename Arrangement::template arrangement<Arity>;

				using TraversalProtocol =
					typename virtual_multipartite_type_list_traversal_protocol<as_type_list<WrapperInstance>...>
					::template with_translation<Translation>;

				return typename template_traversal_workshop<
					TraversalProtocol,
					ContextArrangement,
					typename ModeOption::template index_traverser<ContextArrangement>
				>::traversal{};
			}

			template<typename... WrapperInstance>
			static constexpr auto among()
			{
				static_assert(detail::typewise::error_context<WrapperInstance...>,
					"[logicwise] Error: Incompatible wrapper instance pack!\n"
					"Expected: a pack of pure type lists.");

				return false;
			}

			template<detail::typewise::ListBatch WrapperInstanceBatch>
			static constexpr auto in_batch()
			{
				using Batch = as_type_list<WrapperInstanceBatch>;
				constexpr std::size_t Arity{ Batch::size };
				using ContextArrangement = typename Arrangement::template arrangement<Arity>;

				using TraversalProtocol =
					typename Batch::template transform<as_type_list>
					::template apply<virtual_multipartite_type_list_traversal_protocol>
					::template with_translation<Translation>;

				return typename template_traversal_workshop<
					TraversalProtocol,
					ContextArrangement,
					typename ModeOption::template index_traverser<ContextArrangement>
				>::traversal{};
			}

			template<typename WrapperInstanceBatch>
			static constexpr auto in_batch()
			{
				static_assert(detail::typewise::error_context<WrapperInstanceBatch>,
					"[logicwise] Error: Incompatible wrapper instance batch!\n"
					"Expected: a batch of pure type lists.");

				return false;
			}

		};

		template<typename ModeOption, typename Arrangement,
			template<std::size_t Arity> typename Translation>
		struct [[nodiscard]] valuewise
		{
			template<detail::valuewise::List... WrapperInstance>
			static constexpr auto among()
			{
				constexpr std::size_t Arity{ sizeof...(WrapperInstance) };
				using ContextArrangement = typename Arrangement::template arrangement<Arity>;

				using TraversalProtocol =
					typename virtual_multipartite_value_list_traversal_protocol<as_value_list<WrapperInstance>...>
					::template with_translation<Translation>;

				return typename template_traversal_workshop<
					TraversalProtocol,
					ContextArrangement,
					typename ModeOption::template index_traverser<ContextArrangement>
				>::traversal{};
			}

			template<typename... WrapperInstance>
			static constexpr auto among()
			{
				static_assert(detail::typewise::error_context<WrapperInstance...>,
					"[logicwise] Error: Incompatible wrapper instance pack!\n"
					"Expected: a pack of pure value lists.");

				return false;
			}

			template<detail::valuewise::ListBatch WrapperInstanceBatch>
			static constexpr auto in_batch()
			{
				using Batch = as_type_list<WrapperInstanceBatch>;
				constexpr std::size_t Arity{ Batch::size };
				using ContextArrangement = typename Arrangement::template arrangement<Arity>;

				using TraversalProtocol =
					typename Batch::template transform<as_value_list>
					::template apply<virtual_multipartite_value_list_traversal_protocol>
					::template with_translation<Translation>;

				return typename template_traversal_workshop<
					TraversalProtocol,
					ContextArrangement,
					typename ModeOption::template index_traverser<ContextArrangement>
				>::traversal{};
			}

			template<typename WrapperInstanceBatch>
			static constexpr auto in_batch()
			{
				static_assert(detail::typewise::error_context<WrapperInstanceBatch>,
					"[logicwise] Error: Incompatible wrapper instance batch!\n"
					"Expected: a batch of pure value lists.");

				return false;
			}

		};

		template<typename ModeOption, typename Arrangement,
			template<std::size_t Arity> typename Translation>
		struct [[nodiscard]] instancewise
		{
			template<VectorLike... ContainerType>
			static constexpr auto among(ContainerType&&... container)
			{
				detail::explore_later<ContainerType...>();
				return false;

				/*
				constexpr std::size_t Arity{ sizeof...(ContainerType) };
				using ContextArrangement = typename Arrangement::template arrangement<Arity>;

				using TraversalProtocol =
					typename virtual_multipartite_vector_like_container_traversal_protocol<ContainerType...>
					::template with_translation<Translation>;

				return typename instance_traversal_workshop<
					TraversalProtocol,
					ContextArrangement,
					typename ModeOption::template index_traverser<ContextArrangement>
				>::traversal{ std::forward<ContainerType>(container)... };
				*/
			
			}
			
			template<typename... ContainerType>
			static constexpr auto among(ContainerType&&...)
			{
				static_assert(detail::typewise::error_context<ContainerType...>,
					"[logicwise] Error: Incompatible container pack!\n"
					"Expected: a pack of vector-like containers.");

				return false;
			}

			template<typename ContainerBatchType>
			static constexpr auto in_batch(ContainerBatchType&&)
			{
				static_assert(detail::typewise::error_context<ContainerBatchType>,
					"[logicwise] Container batch not supported.\n"
					"Hint: use 'among(c1, c2, c3, ...)' to pass containers elementwise instead.");

				return false;
			}

		};

	};

}
