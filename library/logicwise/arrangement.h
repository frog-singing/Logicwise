// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include "arrangement/elementwise.h"
#include "arrangement/pairwise.h"
#include "arrangement/tripletwise.h"
#include "arrangement/multipletwise.h"
#include "arrangement/bipartite.h"
#include "arrangement/multipartite.h"
#include "arrangement/algebra.h"


//逻辑导向::排布
namespace logicwise::arrangement
{
	//排布::逐元素 arrangement::elementwise================================================================================

	using detail::element;				//单个元素
	using detail::palindrome_element;	//回文序列元素

	//排布::逐对 arrangement::pairwise================================================================================

	using detail::permutation_pair;			//排列对
	using detail::combination_pair;			//组合对
	using detail::cartesian_power_pair;		//笛卡尔幂对
	using detail::multichoose_pair;			//多重组合对
	using detail::linear_adjacent_pair;		//单向线性相邻对
	using detail::circular_adjacent_pair;	//单向环状相邻对

	//排布::逐三元组 arrangement::tripletwise================================================================================

	using detail::permutation_triplet;			//排列三元组
	using detail::combination_triplet;			//组合三元组
	using detail::cartesian_power_triplet;		//笛卡尔幂三元组
	using detail::multichoose_triplet;			//多重组合三元组
	using detail::linear_adjacent_triplet;		//单向线性相邻三元组
	using detail::circular_adjacent_triplet;	//单向环状相邻三元组

	//排布::逐多元组 arrangement::multipletwise================================================================================

	//需要明确元数 Requires explicit arity
	// Pattern: XXX_multiplet<Arity> (e.g., combination_multiplet<3>)

	using detail::permutation_multiplet;		//排列多元组
	using detail::combination_multiplet;		//组合多元组
	using detail::cartesian_power_multiplet;	//笛卡尔幂多元组
	using detail::multichoose_multiplet;		//多重组合多元组
	using detail::linear_adjacent_multiplet;	//单向线性相邻多元组
	using detail::circular_adjacent_multiplet;	//单向环状相邻多元组

	//排布::二部 arrangement::bipartite================================================================================

	using detail::cartesian_product_pair;	//笛卡尔积对
	using detail::zip_pair_truncation;		//截断对齐对
	using detail::zip_pair_matching;		//匹配对齐对
	using detail::zip_pair_padding;			//填充对齐对

	//排布::多部 arrangement::multipartite================================================================================

	using detail::cartesian_product_tuple;	//笛卡尔积多元组
	using detail::zip_tuple_truncation;		//截断对齐多元组
	using detail::zip_tuple_matching;		//匹配对齐多元组
	using detail::zip_tuple_padding;		//填充对齐多元组

	//排布::代数 arrangement::algebra================================================================================

	using detail::reverse_arrangement;	//反转排布，提供 -arrangement 重载
	using detail::compose_arrangement;	//复合排布，提供 left_arrangement | right_arrangement 重载

}
