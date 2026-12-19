// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/list.h>
#include <logicwise/index/type.h>
#include <logicwise/arrangement/view_arrangement/view_arrangement.h>
#include <cstddef> //用于 std::size_t
#include <utility> //用于 std::index_sequence, std::make_index_sequence


//逻辑导向::细节
namespace logicwise::detail
{
	//语义::填充 semantics::padding================================================================================

	//确保 PadList 是 type_list 的实例
	template<typename PadList>
	struct base_type_list_aligning_padding_translation
	{
		template<std::size_t Arity>
		struct with_arity
		{
			static_assert(PadList::size == Arity, "[logicwise] PadList size and Arity mismatch.");

			using index_type = typename IndexTraitPadding<Arity>::index_type;
			using embedded_index_type = typename IndexTrait<Arity>::index_type;

			//确保 List 是 type_list 的实例
			template<typename List, index_type Index, std::size_t Position>
			struct element_impl
			{
				static_assert(Position < Arity, "[logicwise] Position out of Arity range.");

				static constexpr bool should_pad{ Index.should_pad[Position] };

				template<bool ShouldPad>
				struct element_resolver
				{
					using element = typename List::template element<Index[Position]>;
				};

				//使用 requires ShouldPad 而非模式匹配，避免内部类发生全特化
				template<bool ShouldPad> requires ShouldPad
				struct element_resolver<ShouldPad>
				{
					using element = typename PadList::template element<Position>;
				};

				using element = typename element_resolver<should_pad>::element;
			};

			template<typename List, index_type Index, std::size_t Position>
			using element = typename element_impl<List, Index, Position>::element;

			//确保 List 是 type_list 的实例
			template<typename... List>
			struct material_shifter
			{
				static_assert(sizeof...(List) == Arity, "[logicwise] List count and Arity mismatch.");

				//当 sizeof...(List) == 0 时，max_extent 不会被调用，但是需要一个默认值
				static constexpr std::size_t max_extent = []{
					if constexpr (sizeof...(List) == 0) { return 0; }
					else { return Extent{ List::size... }.max(); }
				}();

				template<typename CurrentList, std::size_t CurrentColumn>
				struct padded_list_impl
				{
					using pad = typename PadList::template element<CurrentColumn>;
					template<std::size_t> using repeated_pad = pad;

					template<typename IndexSequence> struct append_padding_tail_impl;
					template<std::size_t... PaddingRow> struct append_padding_tail_impl<std::index_sequence<PaddingRow...>>
					{
						template<typename... RawType>
						using append_padding_tail = type_list<RawType..., repeated_pad<PaddingRow>...>;
					};

					template<typename... RawType>
					using append_padding_tail =
						typename append_padding_tail_impl<std::make_index_sequence<max_extent - CurrentList::size>>
						::template append_padding_tail<RawType...>;

					using padded_list = typename CurrentList::template apply<append_padding_tail>;
				};

				template<typename CurrentList, std::size_t CurrentColumn>
				using padded_list = typename padded_list_impl<CurrentList, CurrentColumn>::padded_list;

				template<typename IndexSequence> struct apply_impl;
				template<std::size_t... Column> struct apply_impl<std::index_sequence<Column...>>
				{
					template<template<typename...> typename MaterialAgent>
					using apply = MaterialAgent<padded_list<List, Column>...>;
				};

				template<template<typename...> typename MaterialAgent>
				using apply = typename apply_impl<std::make_index_sequence<Arity>>
					::template apply<MaterialAgent>;
			};

			static constexpr embedded_index_type project(const index_type& index) noexcept
			{
				return index.component;
			}

		};

	};

	//确保 PadList 是 type_list 的实例
	template<typename PadList>
	struct bipartite_type_list_aligning_padding_translation
	{
		template<std::size_t Arity> requires (Arity == 2)
		struct with_arity
			: base_type_list_aligning_padding_translation<PadList>::template with_arity<2>
		{
			template<Extent2D ContextExtent>
			using view_arrangement = bipartite_view_arrangement_with_padding<ContextExtent>;
		};
	};

	//确保 PadList 是 type_list 的实例
	template<typename PadList>
	struct multipartite_type_list_aligning_padding_translation
	{
		template<std::size_t Arity>
		struct with_arity
			: base_type_list_aligning_padding_translation<PadList>::template with_arity<Arity>
		{
			template<Extent<Arity> ContextExtent>
			using view_arrangement = multipartite_view_arrangement_with_padding<ContextExtent>;
		};
	};

}
