// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/mode/view/template/adaptor.h>
#include "agent.h"
#include "error_reporter.h"
#include "materializer.h"
#include "view_shifter.h"


namespace logicwise::detail
{
	template<typename MaterialAgent>
	struct type_list_view_protocol_ticket;

	template<typename ViewWorkshop>
	struct type_list_view_extended_core;
}


//逻辑导向::细节
namespace logicwise::detail
{
	//语义::物料 semantics::material================================================================================

	//确保 List 是 type_list 的实例
	template<typename List>
	using type_list_view_protocol =
		type_list_view_protocol_ticket<
			type_list_agent<List>
		>;

	template<typename MaterialAgent>
	struct type_list_view_protocol_ticket
	{
		using material_agent	= MaterialAgent;
		using view_adaptor		= template_view_adaptor;
		using error_reporter	= type_list_error_reporter;

		template<typename ViewWorkshop>
		using extended_core = type_list_view_extended_core<ViewWorkshop>;

		template<auto Data>
		struct materializer
			: type_list_materializer<material_agent, Data>::elementwise
		{};

		template<auto Data>
		using shifter = typename type_list_view_shifter<material_agent, Data>::shifter;

	};

	template<typename ViewWorkshop>
	struct type_list_view_extended_core
	{
		using basic_core		= typename ViewWorkshop::basic_core;
		using material_agent	= typename ViewWorkshop::material_agent;
		using view_adaptor		= typename ViewWorkshop::view_adaptor;
		using extent_trait		= typename ViewWorkshop::extent_trait;

		template<typename Adaptor>
		using new_view = typename ViewWorkshop::template new_view<Adaptor>;

		//--------------------------------------------------------------------------------

		using index_type = typename material_agent::index_type;

		template<template<typename> typename Predicate, index_type ProbeIndex>
		using trait_predicate_solver = typename material_agent::template trait_predicate_solver<Predicate, ProbeIndex>;

		template<template<typename, typename> typename HomogeneousRelation, index_type ProbeIndex1, index_type ProbeIndex2>
		using trait_homogeneous_relation_solver =
			typename material_agent::template trait_homogeneous_relation_solver<HomogeneousRelation, ProbeIndex1, ProbeIndex2>;

		static constexpr auto probe_index = extent_trait::probe_index;

		//================================================================================

		struct core : basic_core
		{
			using basic_core::take_while;
			using basic_core::take_until;
			using basic_core::drop_while;
			using basic_core::drop_until;
			using basic_core::take_last_while;
			using basic_core::take_last_until;
			using basic_core::drop_last_while;
			using basic_core::drop_last_until;

			using basic_core::select;
			using basic_core::remove;

			using basic_core::unique_first;
			using basic_core::unique_last;
			using basic_core::unique_adjacent_first;
			using basic_core::unique_adjacent_last;

			using basic_core::sort;

			using basic_core::sort_with_partial_weak_order;
			using basic_core::unique_first_with_partial_weak_order;
			using basic_core::unique_last_with_partial_weak_order;

			using basic_core::sort_topologically;

			using basic_core::sort_topologically_with_partial_partial_order;

			//================================================================================

			template<template<typename> typename Predicate>
			static constexpr auto take_while()
			{
				return new_view< typename view_adaptor::template take_while<
					trait_predicate_solver<Predicate, probe_index>
				> >{};
			}

			template<template<typename> typename Predicate>
			static constexpr auto take_until()
			{
				return new_view< typename view_adaptor::template take_until<
					trait_predicate_solver<Predicate, probe_index>
				> >{};
			}

			template<template<typename> typename Predicate>
			static constexpr auto drop_while()
			{
				return new_view< typename view_adaptor::template drop_while<
					trait_predicate_solver<Predicate, probe_index>
				> >{};
			}

			template<template<typename> typename Predicate>
			static constexpr auto drop_until()
			{
				return new_view< typename view_adaptor::template drop_until<
					trait_predicate_solver<Predicate, probe_index>
				> >{};
			}

			template<template<typename> typename Predicate>
			static constexpr auto take_last_while()
			{
				return new_view< typename view_adaptor::template take_last_while<
					trait_predicate_solver<Predicate, probe_index>
				> >{};
			}

			template<template<typename> typename Predicate>
			static constexpr auto take_last_until()
			{
				return new_view< typename view_adaptor::template take_last_until<
					trait_predicate_solver<Predicate, probe_index>
				> >{};
			}

			template<template<typename> typename Predicate>
			static constexpr auto drop_last_while()
			{
				return new_view< typename view_adaptor::template drop_last_while<
					trait_predicate_solver<Predicate, probe_index>
				> >{};
			}

			template<template<typename> typename Predicate>
			static constexpr auto drop_last_until()
			{
				return new_view< typename view_adaptor::template drop_last_until<
					trait_predicate_solver<Predicate, probe_index>
				> >{};
			}

			//--------------------------------------------------------------------------------

			template<template<typename> typename Predicate>
			static constexpr auto select()
			{
				return new_view< typename view_adaptor::template select<
					trait_predicate_solver<Predicate, probe_index>
				> >{};
			}

			template<template<typename> typename Predicate>
			static constexpr auto remove()
			{
				return new_view< typename view_adaptor::template remove<
					trait_predicate_solver<Predicate, probe_index>
				> >{};
			}

			//--------------------------------------------------------------------------------

			template<template<typename, typename> typename EquivalenceRelation>
			static constexpr auto unique_first()
			{
				return new_view< typename view_adaptor::template unique_first<
					trait_homogeneous_relation_solver<EquivalenceRelation, probe_index, probe_index>
				> >{};
			}

			template<template<typename, typename> typename EquivalenceRelation>
			static constexpr auto unique_last()
			{
				return new_view< typename view_adaptor::template unique_last<
					trait_homogeneous_relation_solver<EquivalenceRelation, probe_index, probe_index>
				> >{};
			}

			template<template<typename, typename> typename EquivalenceRelation>
			static constexpr auto unique_adjacent_first()
			{
				return new_view< typename view_adaptor::template unique_adjacent_first<
					trait_homogeneous_relation_solver<EquivalenceRelation, probe_index, probe_index>
				> >{};
			}

			template<template<typename, typename> typename EquivalenceRelation>
			static constexpr auto unique_adjacent_last()
			{
				return new_view< typename view_adaptor::template unique_adjacent_last<
					trait_homogeneous_relation_solver<EquivalenceRelation, probe_index, probe_index>
				> >{};
			}

			//--------------------------------------------------------------------------------

			template<template<typename, typename> typename StrictWeakOrder>
			static constexpr auto sort()
			{
				return new_view< typename view_adaptor::template sort<
					trait_homogeneous_relation_solver<StrictWeakOrder, probe_index, probe_index>
				> >{};
			}

			//--------------------------------------------------------------------------------

			template<template<typename, typename> typename PartialWeakOrder>
			static constexpr auto sort_with_partial_weak_order()
			{
				return new_view< typename view_adaptor::template sort_with_partial_weak_order<
					trait_homogeneous_relation_solver<PartialWeakOrder, probe_index, probe_index>
				> >{};
			}

			template<template<typename, typename> typename PartialWeakOrder>
			static constexpr auto unique_first_with_partial_weak_order()
			{
				return new_view< typename view_adaptor::template unique_first_with_partial_weak_order<
					trait_homogeneous_relation_solver<PartialWeakOrder, probe_index, probe_index>
				> >{};
			}

			template<template<typename, typename> typename PartialWeakOrder>
			static constexpr auto unique_last_with_partial_weak_order()
			{
				return new_view< typename view_adaptor::template unique_last_with_partial_weak_order<
					trait_homogeneous_relation_solver<PartialWeakOrder, probe_index, probe_index>
				> >{};
			}

			//--------------------------------------------------------------------------------

			template<template<typename, typename> typename AcyclicRelation>
			static constexpr auto sort_topologically()
			{
				return new_view< typename view_adaptor::template sort_topologically<
					trait_homogeneous_relation_solver<AcyclicRelation, probe_index, probe_index>
				> >{};
			}

			//--------------------------------------------------------------------------------

			template<template<typename, typename> typename PartialPartialOrder>
			static constexpr auto sort_topologically_with_partial_partial_order()
			{
				return new_view< typename view_adaptor::template sort_topologically_with_partial_partial_order<
					trait_homogeneous_relation_solver<PartialPartialOrder, probe_index, probe_index>
				> >{};
			}

		};

	};

}
