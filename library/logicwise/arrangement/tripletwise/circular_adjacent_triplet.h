// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/arrangement/multipletwise/circular_adjacent_multiplet.h>


//逻辑维度::细节
namespace logicwise::detail
{
	//排布::逐三元组 arrangement::tripletwise================================================================================

	//单向环状相邻三元组
	using circular_adjacent_triplet = circular_adjacent_multiplet<3>;

}
