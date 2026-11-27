// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once

//逻辑导向 logicwise
//聚合头文件
#include <logicwise/rangewise.h>
#include <logicwise/mode.h>
#include <logicwise/arrangement.h>
#include <logicwise/wrapper.h>
#include <logicwise/relation.h>
#include <logicwise/toolbox.h>


//逻辑导向::展平一切
namespace logicwise::flatten_all
{
    using logicwise::rangewise;

    using namespace logicwise::quantifier;
    using namespace logicwise::mode;
    using namespace logicwise::arrangement;
    using namespace logicwise::wrapper;
    namespace typewise  = logicwise::typewise;
    namespace valuewise = logicwise::valuewise;
    using namespace logicwise::toolbox;
    
}
