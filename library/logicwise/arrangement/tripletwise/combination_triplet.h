// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/arrangement/multipletwise/combination_multiplet.h>


//逻辑维度::细节
namespace logicwise::detail
{
	//排布::逐三元组 arrangement::tripletwise================================================================================

	//保序组合三元组
	using combination_triplet = combination_multiplet<3>;

}
