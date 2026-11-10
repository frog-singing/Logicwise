// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/arrangement/type.h>
#include <logicwise/index/type.h>
#include <logicwise/semantics/guard/safe_integer_cast.h>
#include <logicwise/arrangement/voidwise/void.h>
#include <logicwise/arrangement/elementwise/element.h>
#include <logicwise/arrangement/bipartite/zip_pair_padding.h>
#include <cstddef> //用于 std::size_t
#include <cassert> //用于 assert


namespace logicwise::detail
{
	template<std::size_t Arity>
	struct zip_tuple_padding_impl;

	struct zip_tuple_padding;
}


//逻辑维度::细节
namespace logicwise::detail
{
	//排布::多部 arrangement::multipartite================================================================================

	//填充对齐多元组
	template<std::size_t Arity>
	struct zip_tuple_padding_impl : multipartite_arrangement_tag, arrangement_with_padding_tag
	{
		using type = zip_tuple_padding_impl;

		static constexpr std::size_t arity{ Arity };

		using extent_type = Extent<arity>;
		using index_trait = IndexTraitPadding<arity>;
		using index_type = typename index_trait::index_type;
		using index_integer_type = int;


		//虚拟排布不提供 valid_index 方法


		//使用 const extent_type&
		//使用 const index_type&
	};

	template<> struct zip_tuple_padding_impl<0> { using type = multipartite_void; };
	template<> struct zip_tuple_padding_impl<1> { using type = multipartite_element; };
	template<> struct zip_tuple_padding_impl<2> { using type = multipartite_zip_pair_padding; };

	struct zip_tuple_padding : multipartite_arrangement_tag
	{
		template<std::size_t Arity>
		using arrangement = zip_tuple_padding_impl<Arity>::type;
	};

}
