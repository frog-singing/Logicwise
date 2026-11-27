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
	struct template_binary_computation_primitive
	{
		using index_type = typename MaterialAgent::index_type;

		struct rangewise
		{
			//调用 invoke--------------------------------------------------------------------------------

			template<index_type Index1, index_type Index2, typename InvocableType>
			static constexpr decltype(auto) invoke_at_impl(InvocableType&& invocable)
			{
				return std::forward<InvocableType>(invocable).template operator() <
					MaterialAgent::template lookup<Index1>(),
					MaterialAgent::template lookup<Index2>()
				> ();
			}

			template<typename Invocable, index_type Index1, index_type Index2>
			static constexpr decltype(auto) invoke_at()
			{
				return invoke_at_impl<Index1, Index2>(std::remove_reference_t<Invocable>{});
			}

		};

	};

}
