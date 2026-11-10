// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/arrangement/type.h>
#include <logicwise/index/type.h>
#include <logicwise/semantics/guard/safe_integer_cast.h>
#include <logicwise/arrangement/voidwise/void.h>
#include <logicwise/arrangement/elementwise/element.h>
#include <logicwise/arrangement/bipartite/zip_pair_matching.h>
#include <cstddef> //用于 std::size_t
#include <cassert> //用于 assert


namespace logicwise::detail
{
	template<std::size_t Arity>
	struct zip_tuple_matching_impl;

	struct zip_tuple_matching;
}


//逻辑维度::细节
namespace logicwise::detail
{
	//排布::多部 arrangement::multipartite================================================================================

	//匹配对齐多元组
	template<std::size_t Arity>
	struct zip_tuple_matching_impl : multipartite_arrangement_tag
	{
		using type = zip_tuple_matching_impl;

		static constexpr std::size_t arity{ Arity };

		using extent_type = Extent<arity>;
		using index_trait = IndexTrait<arity>;
		using index_type = typename index_trait::index_type;
		using index_integer_type = int;



		/*
		template<extent_type Extent>
		static constexpr bool ValidExtent = []{
			static_assert(Extent.i() == Extent.j(), "[logicwise] Extent component mismatch.");
			return true;
		}();
		*/


		//使用 const extent_type&
		//使用 const index_type&
	};

	template<> struct zip_tuple_matching_impl<0> { using type = multipartite_void; };
	template<> struct zip_tuple_matching_impl<1> { using type = multipartite_element; };
	template<> struct zip_tuple_matching_impl<2> { using type = multipartite_zip_pair_matching; };

	struct zip_tuple_matching : multipartite_arrangement_tag
	{
		template<std::size_t Arity>
		using arrangement = zip_tuple_matching_impl<Arity>::type;
	};

}
