// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/list.h>
#include <logicwise/semantics/material/component/materializer/default_container_type.h>
#include "error_reporter.h"
#include <concepts> //用于 std::same_as，C++20标准
#include <utility> //用于 std::index_sequence, std::make_index_sequence
#include <cstddef> //用于 std::size_t
#include <variant> //用于 std::monostate
#include <array> //用于 std::array


//逻辑导向::细节
namespace logicwise::detail
{
	//语义::物料 semantics::material================================================================================

	template<typename MaterialAgent, auto Data>
	struct type_list_materializer
	{
		using unary_computation_primitive = typename MaterialAgent::unary_computation_primitive;
		using error_reporter = type_list_error_reporter;

		struct elementwise
		{
			template<template<typename...> typename TypeWrapper = type_list>
			[[nodiscard]] static constexpr auto bake()
			{
				return [] <std::size_t... I> (std::index_sequence<I...>) {
					return TypeWrapper<
						typename MaterialAgent::template element<Data[I]>...
					>{};
				}(std::make_index_sequence<Data.size>{});
			}

			//只能用于 decltype
			//for decltype only
			template<template<typename...> typename TypeWrapper = type_list>
			[[nodiscard]] static constexpr auto bake_for_decltype()
			{
				return [] <std::size_t... I> (std::index_sequence<I...>) ->
					TypeWrapper<
						typename MaterialAgent::template element<Data[I]>...
					>
				{ /*不安全 unsafe*/ }(std::make_index_sequence<Data.size>{});
			}

			//--------------------------------------------------------------------------------

			template<
				template<typename...> typename TypeWrapper = type_list,
				typename Mapping
			>
				requires (Data.size == 0) || requires
			{
				typename decltype(unary_computation_primitive::elementwise
					::template invoke_at<Mapping, Data[0]>())::type;
			}
			[[nodiscard]] static constexpr auto forge_into_type(Mapping&&)
			{
				return [] <std::size_t... I> (std::index_sequence<I...>) {
					return TypeWrapper<
						typename decltype(unary_computation_primitive::elementwise
							::template invoke_at<Mapping, Data[I]>())::type...
					>{};
				}(std::make_index_sequence<Data.size>{});
			}

			template<
				template<typename> typename Mapping,
				template<typename...> typename TypeWrapper = type_list
			>
			[[nodiscard]] static constexpr auto forge_into_type()
			{
				return [] <std::size_t... I> (std::index_sequence<I...>) {
					return TypeWrapper<
						Mapping< typename MaterialAgent::template element<Data[I]> >...
					>{};
				}(std::make_index_sequence<Data.size>{});
			}

			template<
				template<auto...> typename ValueWrapper = value_list,
				typename Mapping
			>
				requires (Data.size == 0) || requires
			{
				unary_computation_primitive::elementwise
					::template invoke_at<Mapping, Data[0]>();
			}
			[[nodiscard]] static constexpr auto forge_into_value(Mapping&&)
			{
				return [] <std::size_t... I> (std::index_sequence<I...>) {
					return ValueWrapper<
						unary_computation_primitive::elementwise
						::template invoke_at<Mapping, Data[I]>()...
					>{};
				}(std::make_index_sequence<Data.size>{});
			}

			template<
				typename ContainerType = default_container_type,
				typename MappingType
			>
				requires (Data.size == 0) || requires(MappingType & mapping)
			{
				unary_computation_primitive::elementwise
					::template invoke_at<Data[0]>(mapping);
			}
			[[nodiscard]] static constexpr auto forge_into_instance(MappingType&& mapping)
			{
				if constexpr (std::same_as<ContainerType, default_container_type>)
				{
					if constexpr (Data.size == 0)
					{
						return std::array<std::monostate, 0>{};
					}
					else
					{
						return [&] <std::size_t... I> (std::index_sequence<I...>) {
							return std::array{
								unary_computation_primitive::elementwise
								::template invoke_at<Data[I]>(mapping)...
							};
						}(std::make_index_sequence<Data.size>{});
					}
				}
				else
				{
					return [&] <std::size_t... I> (std::index_sequence<I...>) {
						return ContainerType{
							unary_computation_primitive::elementwise
							::template invoke_at<Data[I]>(mapping)...
						};
					}(std::make_index_sequence<Data.size>{});
				}
			}

			template<
				template<typename...> typename TypeWrapper,
				typename MappingType
			>
				requires (Data.size == 0) || requires(MappingType & mapping)
			{
				unary_computation_primitive::elementwise
					::template invoke_at<Data[0]>(mapping);
			}
			[[nodiscard]] static constexpr auto forge_into_instance(MappingType&& mapping)
			{
				return [&] <std::size_t... I> (std::index_sequence<I...>) {
					return TypeWrapper<
						typename MaterialAgent::template element<Data[I]>...
					>
					{
						unary_computation_primitive::elementwise
							::template invoke_at<Data[I]>(mapping)...
					};
				}(std::make_index_sequence<Data.size>{});
			}

			//================================================================================

			template<
				template<typename...> typename TypeWrapper = type_list,
				typename Mapping
			>
			static constexpr auto forge_into_type(Mapping&&)
			{
				error_reporter::elementwise::template incompatible_to_type_mapping<Mapping>();

				return TypeWrapper<>{};
			}

			template<
				template<auto...> typename ValueWrapper = value_list,
				typename Mapping
			>
			static constexpr auto forge_into_value(Mapping&&)
			{
				error_reporter::elementwise::template incompatible_to_value_mapping<Mapping>();

				return ValueWrapper<>{};
			}

			template<
				typename ContainerType = default_container_type,
				typename MappingType
			>
			static constexpr auto forge_into_instance(MappingType&&)
			{
				error_reporter::elementwise::template incompatible_to_instance_mapping<MappingType>();

				return ContainerType{};
			}

			template<
				template<typename...> typename TypeWrapper,
				typename MappingType
			>
			static constexpr auto forge_into_instance(MappingType&&)
			{
				error_reporter::elementwise::template incompatible_to_instance_mapping<MappingType>();

				return TypeWrapper<>{};
			}

		};

	};

}
