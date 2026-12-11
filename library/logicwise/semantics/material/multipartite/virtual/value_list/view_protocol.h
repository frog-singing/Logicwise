// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/index/type.h>
#include <logicwise/mode/view/template/adaptor.h>
#include <logicwise/mode/view/template/workshop.h>
#include <logicwise/semantics/material/component/error_reporter/multi_value_list.h>
#include <logicwise/semantics/material/component/extended_core/multi_value_list/view.h>
#include <logicwise/semantics/material/component/materializer/multi_value_list.h>
#include <logicwise/semantics/material/multipartite/concrete/value_list/view_protocol.h>
#include "agent.h"
#include <cstddef> //用于 std::size_t
#include <array> //用于 std::array


//逻辑导向::细节
namespace logicwise::detail
{
	//语义::物料 semantics::material================================================================================

	//确保 List 能够被 Translation 解析
	template<typename... List>
	struct virtual_multipartite_value_list_view_protocol
	{
		template<template<std::size_t Arity> typename Translation>
		struct with_translation
		{
			using material_agent = typename virtual_multipartite_value_list_agent<List...>
				::template with_translation<Translation>;

			using view_adaptor		= template_view_adaptor;
			using error_reporter	= multi_value_list_error_reporter<material_agent>;

			template<typename ViewWorkshop>
			using extended_core = multi_value_list_view_extended_core<ViewWorkshop>;

			template<auto Data>
			struct materializer
				: multi_value_list_materializer<material_agent, Data>::elementwise
				, multi_value_list_materializer<material_agent, Data>::rangewise
			{};

			template<auto Data>
			struct shifter
			{
				[[nodiscard]] static constexpr auto to_arrangement()
				{
					return typename material_agent::translation
						::template view_arrangement<material_agent::extent>
						::template with_data<Data>{};
				}

				[[nodiscard]] static constexpr auto devirtualize()
				{
					using translation = typename material_agent::translation;
					using embedded_index_type = typename translation::embedded_index_type;

					using ConcreteViewProtocol = typename material_agent
						::template apply<translation::template material_shifter>
						::template apply<multipartite_value_list_view_protocol>;

					constexpr std::size_t Size{ Data.size };

					constexpr auto ConcreteData = []{

						std::array<embedded_index_type, Size> concrete_index_array{};

						for (std::size_t i{ 0 }; i < Size; ++i)
						{
							concrete_index_array[i] = translation::project(Data[i]);
						}

						return ViewData{ concrete_index_array, 0, Size };
					}();

					return typename template_view_workshop<
						ConcreteViewProtocol,
						ConcreteData
					>::view{};
				}

			};

		};

	};

}
