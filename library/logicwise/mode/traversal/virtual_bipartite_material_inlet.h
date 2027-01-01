// Logicwise
// Copyright (c) 2027 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/exosuit.h>
#include <logicwise/external_detail/list.h>
#include <logicwise/external_detail/vector_like.h>
#include <logicwise/semantics/material/bipartite/virtual/type_list/traversal_protocol.h>
#include <logicwise/semantics/material/bipartite/virtual/value_list/traversal_protocol.h>

#include "template/workshop.h"
#include "instance/workshop.h"
#include <utility> //用于 std::forward


//逻辑导向::细节
namespace logicwise::detail
{
	//模式::遍历 mode::traversal================================================================================

	struct virtual_bipartite_traversal_material_inlet
	{
		template<typename ModeOption, typename Arrangement, typename Translation>
		struct [[nodiscard]] typewise
		{
			template<detail::typewise::List WrapperInstanceA, detail::typewise::List WrapperInstanceB>
			static constexpr auto between()
			{
				using TraversalProtocol =
					typename virtual_bipartite_type_list_traversal_protocol<
						as_type_list<WrapperInstanceA>,
						as_type_list<WrapperInstanceB>
					>::template with_translation<Translation>;

				return typename template_traversal_workshop<
					TraversalProtocol,
					Arrangement,
					typename ModeOption::template index_traverser<Arrangement>
				>::traversal{};
			}

			template<typename WrapperInstanceA, typename WrapperInstanceB>
			static constexpr auto between()
			{
				static_assert(detail::typewise::error_context<WrapperInstanceA, WrapperInstanceB>,
					"[logicwise] Error: Incompatible wrapper instance!\n"
					"Expected: a pure type list and a pure type list.");

				return false;
			}

		};

		template<typename ModeOption, typename Arrangement, typename Translation>
		struct [[nodiscard]] valuewise
		{
			template<detail::valuewise::List WrapperInstanceA, detail::valuewise::List WrapperInstanceB>
			static constexpr auto between()
			{
				using TraversalProtocol =
					typename virtual_bipartite_value_list_traversal_protocol<
						as_value_list<WrapperInstanceA>,
						as_value_list<WrapperInstanceB>
					>::template with_translation<Translation>;

				return typename template_traversal_workshop<
					TraversalProtocol,
					Arrangement,
					typename ModeOption::template index_traverser<Arrangement>
				>::traversal{};
			}

			template<typename WrapperInstanceA, typename WrapperInstanceB>
			static constexpr auto between()
			{
				static_assert(detail::typewise::error_context<WrapperInstanceA, WrapperInstanceB>,
					"[logicwise] Error: Incompatible wrapper instance!\n"
					"Expected: a pure value list and a pure value list.");

				return false;
			}

		};

		template<typename ModeOption, typename Arrangement, typename Translation>
		struct [[nodiscard]] type_value
		{
			template<detail::typewise::List WrapperInstanceA, detail::valuewise::List WrapperInstanceB>
			static constexpr auto between()
			{
				detail::explore_later<WrapperInstanceA, WrapperInstanceB>();
				return false;

				/*
				using TraversalProtocol =
					typename virtual_bipartite_type_list_value_list_traversal_protocol<
						as_type_list<WrapperInstanceA>,
						as_value_list<WrapperInstanceB>
					>::template with_translation<Translation>;

				return typename template_traversal_workshop<
					TraversalProtocol,
					Arrangement,
					typename ModeOption::template index_traverser<Arrangement>
				>::traversal{};
				*/
			}

			template<typename WrapperInstanceA, typename WrapperInstanceB>
			static constexpr auto between()
			{
				static_assert(detail::typewise::error_context<WrapperInstanceA, WrapperInstanceB>,
					"[logicwise] Error: Incompatible wrapper instance!\n"
					"Expected: a pure type list and a pure value list.");

				return false;
			}

		};

		template<typename ModeOption, typename Arrangement, typename Translation>
		struct [[nodiscard]] value_type
		{
			template<detail::valuewise::List WrapperInstanceA, detail::typewise::List WrapperInstanceB>
			static constexpr auto between()
			{
				detail::explore_later<WrapperInstanceA, WrapperInstanceB>();
				return false;

				/*
				using TraversalProtocol =
					typename virtual_bipartite_value_list_type_list_traversal_protocol<
						as_value_list<WrapperInstanceA>,
						as_type_list<WrapperInstanceB>
					>::template with_translation<Translation>;

				return typename template_traversal_workshop<
					TraversalProtocol,
					Arrangement,
					typename ModeOption::template index_traverser<Arrangement>
				>::traversal{};
				*/
			}

			template<typename WrapperInstanceA, typename WrapperInstanceB>
			static constexpr auto between()
			{
				static_assert(detail::typewise::error_context<WrapperInstanceA, WrapperInstanceB>,
					"[logicwise] Error: Incompatible wrapper instance!\n"
					"Expected: a pure value list and a pure type list.");

				return false;
			}

		};

		template<typename ModeOption, typename Arrangement, typename Translation>
		struct [[nodiscard]] instancewise
		{
			template<VectorLike ContainerTypeA, VectorLike ContainerTypeB>
			static constexpr auto between(ContainerTypeA&& containerA, ContainerTypeB&& containerB)
			{
				detail::explore_later<ContainerTypeA, ContainerTypeB>();
				return false;

			}

			template<typename ContainerTypeA, typename ContainerTypeB>
			static constexpr auto between(ContainerTypeA&&, ContainerTypeB&&)
			{
				static_assert(detail::typewise::error_context<ContainerTypeA, ContainerTypeB>,
					"[logicwise] Error: Incompatible container!\n"
					"Expected: vector-like container.");

				return false;
			}

		};

		template<typename ModeOption, typename Arrangement, typename Translation>
		struct [[nodiscard]] type_instance
		{
			template<detail::typewise::List WrapperInstance, VectorLike ContainerType>
			static constexpr auto between(ContainerType&& container)
			{
				detail::explore_later<WrapperInstance, ContainerType>();
				return false;

			}

			template<typename WrapperInstance, typename ContainerType>
			static constexpr auto between(ContainerType&&)
			{
				static_assert(detail::typewise::error_context<WrapperInstance, ContainerType>,
					"[logicwise] Error: Incompatible wrapper instance or container!\n"
					"Expected wrapper instance: pure type list.\n"
					"Expected container: vector-like container.");

				return false;
			}

		};

		template<typename ModeOption, typename Arrangement, typename Translation>
		struct [[nodiscard]] value_instance
		{
			template<detail::valuewise::List WrapperInstance, VectorLike ContainerType>
			static constexpr auto between(ContainerType&& container)
			{
				detail::explore_later<WrapperInstance, ContainerType>();
				return false;

			}

			template<typename WrapperInstance, typename ContainerType>
			static constexpr auto between(ContainerType&&)
			{
				static_assert(detail::typewise::error_context<WrapperInstance, ContainerType>,
					"[logicwise] Error: Incompatible wrapper instance or container!\n"
					"Expected wrapper instance: pure value list.\n"
					"Expected container: vector-like container.");

				return false;
			}

		};

	};

}
