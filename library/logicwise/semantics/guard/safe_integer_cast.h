// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <concepts> //用于 std::integral，C++20标准
#include <utility> //用于 std::cmp_greater (C++20), std::cmp_less (C++20)
#include <limits> //用于 std::numeric_limits
#include <cassert> //用于 assert
#include <exception> //用于 std::terminate


//逻辑维度::细节
namespace logicwise::detail
{
    //语义::守卫 semantics::guard================================================================================

    template<std::integral Target, std::integral Source>
    [[nodiscard]] constexpr Target safe_integer_cast(Source value) noexcept
    {
        if (std::cmp_greater(value, std::numeric_limits<Target>::max()) ||
            std::cmp_less(value, std::numeric_limits<Target>::min())) [[unlikely]]
        {
            assert(false && "[logicwise] Narrowing conversion : Integer cast overflow.");
            std::terminate();
        }

        return static_cast<Target>(value);
    }

}
