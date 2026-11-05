// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/arrangement/multipletwise/permutation_multiplet.h>


//逻辑维度::细节
namespace logicwise::detail
{
	//排布::逐三元组 arrangement::tripletwise================================================================================

	//全排列三元组
	using permutation_triplet = permutation_multiplet<3>;

}
