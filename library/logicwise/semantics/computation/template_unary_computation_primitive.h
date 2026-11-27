// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <type_traits> //用于 std::remove_reference_t
#include <utility> //用于 std::forward


//逻辑导向::细节
namespace logicwise::detail
{
	//语义::计算 semantics::computation================================================================================

	template<typename MaterialAgent>
	struct template_unary_computation_primitive
	{
		using index_type = typename MaterialAgent::index_type;

		struct rangewise
		{
			//调用 invoke--------------------------------------------------------------------------------

			template<index_type Index, typename InvocableType>
			static constexpr decltype(auto) invoke_at_impl(InvocableType&& invocable)
			{
				return std::forward<InvocableType>(invocable).template operator() <
					MaterialAgent::template lookup<Index>()
				> ();
			}

			template<typename Invocable, index_type Index>
			static constexpr decltype(auto) invoke_at()
			{
				return invoke_at_impl<Index>(std::remove_reference_t<Invocable>{});
			}

			template<index_type Index, typename InvocableType>
			static constexpr decltype(auto) invoke_at(InvocableType&& invocable)
			{
				return invoke_at_impl<Index>(std::forward<InvocableType>(invocable));
			}

			//组合 combine--------------------------------------------------------------------------------

			template<typename Combinator, typename Accumulator, index_type Index>
			using combine_type_at = typename decltype(
				std::remove_reference_t<Combinator>{}.template operator() <
					Accumulator,
					MaterialAgent::template lookup<Index>()
				> ()
			)::type;

			template<typename Combinator, auto Accumulator, index_type Index>
			static constexpr decltype(auto) combine_value_at()
			{
				return std::remove_reference_t<Combinator>{}.template operator() <
					Accumulator,
					MaterialAgent::template lookup<Index>()
				> ();
			}

			template<index_type Index, typename CombinatorType, typename AccumulatorType>
			static constexpr decltype(auto) combine_instance_at(
				CombinatorType&& combinator, AccumulatorType&& accumulator)
			{
				return std::forward<CombinatorType>(combinator).template operator() <
					MaterialAgent::template lookup<Index>()
				> (std::forward<AccumulatorType>(accumulator));
			}

		};

		struct rangewise_with_index
		{
			//调用 invoke--------------------------------------------------------------------------------

			template<index_type Index, typename InvocableType>
			static constexpr decltype(auto) invoke_at_impl(InvocableType&& invocable)
			{
				return std::forward<InvocableType>(invocable).template operator() <
					Index,
					MaterialAgent::template lookup<Index>()
				> ();
			}

			template<typename Invocable, index_type Index>
			static constexpr decltype(auto) invoke_at()
			{
				return invoke_at_impl<Index>(std::remove_reference_t<Invocable>{});
			}

			template<index_type Index, typename InvocableType>
			static constexpr decltype(auto) invoke_at(InvocableType&& invocable)
			{
				return invoke_at_impl<Index>(std::forward<InvocableType>(invocable));
			}

			//组合 combine--------------------------------------------------------------------------------

			template<typename Combinator, typename Accumulator, index_type Index>
			using combine_type_at = typename decltype(
				std::remove_reference_t<Combinator>{}.template operator() <
					Index,
					Accumulator,
					MaterialAgent::template lookup<Index>()
				> ()
			)::type;

			template<typename Combinator, auto Accumulator, index_type Index>
			static constexpr decltype(auto) combine_value_at()
			{
				return std::remove_reference_t<Combinator>{}.template operator() <
					Index,
					Accumulator,
					MaterialAgent::template lookup<Index>()
				> ();
			}

			template<index_type Index, typename CombinatorType, typename AccumulatorType>
			static constexpr decltype(auto) combine_instance_at(
				CombinatorType&& combinator, AccumulatorType&& accumulator)
			{
				return std::forward<CombinatorType>(combinator).template operator() <
					Index,
					MaterialAgent::template lookup<Index>()
				> (std::forward<AccumulatorType>(accumulator));
			}

		};

	};

}
