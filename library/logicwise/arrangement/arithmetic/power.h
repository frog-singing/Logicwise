// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <cstddef> //用于 std::size_t


//逻辑维度::细节
namespace logicwise::detail
{
	//排布::算术 arrangement::arithmetic================================================================================

    constexpr std::size_t power(std::size_t base, std::size_t exponent) noexcept
	{
        std::size_t result{ 1 };
        std::size_t multiplier{ base };
        std::size_t command_sequence{ exponent };

        while (true)
        {
            bool should_multiply{ command_sequence % 2 == 1 }; //如果当前位是 1，乘数乘入结果
            if (should_multiply) { result *= multiplier; } //存在溢出风险，但在类型计算中一般不会发生

            command_sequence >>= 1; //序列右移一位
            if (command_sequence == 0) { return result; } //序列耗尽，返回结果

            multiplier *= multiplier; //乘数平方
        }
	}

}
