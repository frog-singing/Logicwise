// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include "multipletwise.h"


//逻辑导向::细节
namespace logicwise::detail
{
	//排布::逐三元组 arrangement::tripletwise================================================================================

	//排列三元组
	using permutation_triplet = permutation_multiplet<3>;
	
	//组合三元组
	using combination_triplet = combination_multiplet<3>;

	//笛卡尔幂三元组
	using cartesian_power_triplet = cartesian_power_multiplet<3>;

	//多重组合三元组
	using multichoose_triplet = multichoose_multiplet<3>;

	//单向线性相邻三元组
	using linear_adjacent_triplet = linear_adjacent_multiplet<3>;

	//单向环状相邻三元组
	using circular_adjacent_triplet = circular_adjacent_multiplet<3>;

}
