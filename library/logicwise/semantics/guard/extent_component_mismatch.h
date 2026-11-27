// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <cassert> //用于 assert
#include <exception> //用于 std::terminate


//逻辑导向::细节
namespace logicwise::detail
{
    //语义::守卫 semantics::guard================================================================================

    [[noreturn]] inline void extent_component_mismatch() noexcept
    {
        assert(false && "[logicwise] Extent component mismatch.");
        std::terminate();
    }

}
