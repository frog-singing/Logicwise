// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <cstddef> //用于 std::size_t


//逻辑导向::细节
namespace logicwise::detail
{
	//排布::算术 arrangement::arithmetic================================================================================

	constexpr std::size_t multichoose(std::size_t n, std::size_t k) noexcept
	{
		if (n == 0) { return static_cast<std::size_t>(k == 0); }

		const std::size_t partition_count{ n - 1 };
		const std::size_t sample_size{ (std::min)(k, partition_count) };
		const std::size_t base_offset{ (std::max)(k, partition_count) };

		std::size_t count{ 1 };

		for (std::size_t i{ 1 }; i <= sample_size; ++i)
		{
			//存在溢出风险，但在类型计算中一般不会发生
			count = count * (base_offset + i) / i;
		}

		return count;
	}

}
