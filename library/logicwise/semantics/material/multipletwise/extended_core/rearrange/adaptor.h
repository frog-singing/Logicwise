// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <version> //用于 __cpp_expansion_statements (C++26)，C++20标准
#include <logicwise/external_detail/cxx_standard.h>

#include <logicwise/index/type.h>
#include <logicwise/index/remap_index.h>
#include <concepts> //用于 std::same_as，C++20标准
#include <utility> //用于 std::index_sequence, std::make_index_sequence
#include <type_traits> //用于 std::remove_cvref_t (C++20)
#include <cstddef> //用于 std::size_t
#include <ranges> //用于 std::views，C++20标准


//逻辑导向::细节
namespace logicwise::detail
{
	//语义::物料::逐多元组 semantics::material::multipletwise================================================================================

	template<typename ArrangerEvaluator>
	struct rearrange_adaptor
	{
		template<auto Data>
		static constexpr auto adapt()
		{
			constexpr std::size_t Size{ Data.size };
			using index_trait = IndexTypeTrait<typename decltype(Data)::index_type>;
			
			static_assert(requires{ typename index_trait::decomposed_index_type; },
				"[logicwise] Rearrange not applicable to undecomposable index type.");

			using decomposed_index_type = typename index_trait::decomposed_index_type;
			constexpr std::size_t Arity{ index_trait::index_extent.i() };
			constexpr Extent1D TraverserExtent{ Arity };

			auto next_index_array{ Data.template make_index_array<Size>() };

#if defined(__cpp_expansion_statements) && LOGICWISE_CXX_STANDARD >= LOGICWISE_CXX_26
			//C++26
			template for (constexpr std::size_t I : std::views::iota(0uz, Size))
			{
				constexpr auto Index{ Data[I] };

				using Arrangement = std::remove_cvref_t< decltype(
					ArrangerEvaluator::template evaluate<Index>()
				) >;

				static_assert(std::same_as<typename Arrangement::index_type, decomposed_index_type>,
					"[logicwise] Index type mismatch.");

				static_assert(Arrangement::index_count(TraverserExtent) >= Arity, "[logicwise] Too few indices to rearrange.");

				auto& next_index{ next_index_array[I] };
				typename Arrangement::forward_index_traverser traverser{ TraverserExtent };

				for (std::size_t j{ 0 }; j < Arity; ++j)
				{
					next_index[j] = remap_index(traverser.state(), Index);
					traverser.step();
				}
			}
#else
			//C++20
			[&] <std::size_t... I> (std::index_sequence<I...>) {
				(..., [&] <auto Index> {
					using Arrangement = std::remove_cvref_t< decltype(
						ArrangerEvaluator::template evaluate<Index>()
					) >;

					static_assert(std::same_as<typename Arrangement::index_type, decomposed_index_type>,
						"[logicwise] Index type mismatch.");

					static_assert(Arrangement::index_count(TraverserExtent) >= Arity, "[logicwise] Too few indices to rearrange.");

					auto& next_index{ next_index_array[I] };
					typename Arrangement::forward_index_traverser traverser{ TraverserExtent };

					for (std::size_t j{ 0 }; j < Arity; ++j)
					{
						next_index[j] = remap_index(traverser.state(), Index);
						traverser.step();
					}
				}.template operator() < Data[I] > ());
			}(std::make_index_sequence<Size>{});
#endif

			return ViewData{ next_index_array, 0, Size };
		}
	};

}
