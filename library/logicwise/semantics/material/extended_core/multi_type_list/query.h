// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <cstddef> //用于 std::size_t
#include <utility> //用于 std::forward
#include <optional> //用于 std::optional


//逻辑维度::细节
namespace logicwise::detail
{
	//语义::扩展核心 semantics::extended core================================================================================

	template<typename QueryWorkshop>
	struct multi_type_list_query_extended_core
	{
		using basic_core		= typename QueryWorkshop::basic_core;
		using material_agent	= typename QueryWorkshop::material_agent;
		using default_content	= typename QueryWorkshop::default_content;

		//--------------------------------------------------------------------------------

		using index_type = typename material_agent::index_type;
		static constexpr auto null_object = default_content::null_object;

		//================================================================================

		struct core : basic_core
		{
			using basic_core::count;
			using basic_core::find_first_index;
			using basic_core::find_last_index;
			using basic_core::find_first;
			using basic_core::find_last;

			//================================================================================

			template<template<typename...> typename>
			[[nodiscard]] static constexpr std::size_t count() noexcept { return 0; }

			template<template<typename...> typename>
			[[nodiscard]] static constexpr std::optional<index_type> find_first_index() noexcept { return {}; }

			template<template<typename...> typename>
			[[nodiscard]] static constexpr std::optional<index_type> find_last_index() noexcept { return {}; }

			template<template<typename...> typename>
			[[nodiscard]] static constexpr auto find_first() noexcept { return null_object; }

			template<template<typename...> typename>
			[[nodiscard]] static constexpr auto find_last() noexcept { return null_object; }

		};

	};

	template<typename QueryWorkshop>
		requires QueryWorkshop::constraint::traversable_extent
	struct multi_type_list_query_extended_core<QueryWorkshop>
	{
		using basic_core		= typename QueryWorkshop::basic_core;
		using material_agent	= typename QueryWorkshop::material_agent;
		using query_executor	= typename QueryWorkshop::query_executor;
		using default_content	= typename QueryWorkshop::default_content;
		using extent_trait		= typename QueryWorkshop::extent_trait;

		template<typename Executor, typename... Argument>
		static constexpr auto execute_query(Argument&&... argument)
		{
			return QueryWorkshop::template execute_query<Executor>(
				std::forward<Argument>(argument)...
			);
		}

		//--------------------------------------------------------------------------------

		using index_type = typename material_agent::index_type;

		template<template<typename...> typename Predicate, index_type ProbeIndex>
		using trait_predicate_solver = typename material_agent::template trait_predicate_solver<Predicate, ProbeIndex>;

		static constexpr auto probe_index = extent_trait::probe_index;

		//================================================================================

		struct core : basic_core
		{
			using basic_core::count;
			using basic_core::find_first_index;
			using basic_core::find_last_index;
			using basic_core::find_first;
			using basic_core::find_last;

			//================================================================================

			template<template<typename...> typename Predicate>
			[[nodiscard]] static constexpr std::size_t count()
			{
				return execute_query< typename query_executor::count >
					(trait_predicate_solver<Predicate, probe_index>{});
			}

			template<template<typename...> typename Predicate>
			[[nodiscard]] static constexpr std::optional<index_type> find_first_index()
			{
				return execute_query< typename query_executor::find_first_index >
					(trait_predicate_solver<Predicate, probe_index>{});
			}

			template<template<typename...> typename Predicate>
			[[nodiscard]] static constexpr std::optional<index_type> find_last_index()
			{
				return execute_query< typename query_executor::find_last_index >
					(trait_predicate_solver<Predicate, probe_index>{});
			}

			template<template<typename...> typename Predicate>
			[[nodiscard]] static constexpr auto find_first()
			{
				return execute_query< typename query_executor::template find_first<
					default_content, trait_predicate_solver<Predicate, probe_index>
				> >();
			}

			template<template<typename...> typename Predicate>
			[[nodiscard]] static constexpr auto find_last()
			{
				return execute_query< typename query_executor::template find_last<
					default_content, trait_predicate_solver<Predicate, probe_index>
				> >();
			}

		};

	};

}
