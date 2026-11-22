// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <cstddef> //用于 std::size_t


//逻辑维度::细节
namespace logicwise::detail
{
	//排布::算术 arrangement::arithmetic================================================================================

	constexpr std::size_t permutation(std::size_t n, std::size_t k) noexcept
	{
		if (n < k) { return 0; }

		const std::size_t complement_size{ n - k };
		std::size_t count{ 1 };

		for (std::size_t i{ n }; i > complement_size; --i)
		{
			//存在溢出风险，但在类型计算中一般不会发生
			count *= i;
		}

		return count;
	}

}
