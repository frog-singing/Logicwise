// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/list.h>
#include <cstddef> //用于 std::size_t
#include <utility> //用于 std::index_sequence, std::make_index_sequence


//工具箱::数值序列 toolbox::iota================================================================================

//逻辑导向::细节
namespace logicwise::detail
{
	template<typename IndexSequence> struct iota_impl;
	template<std::size_t... I> struct iota_impl<std::index_sequence<I...>>
	{
		template<std::size_t Offset, template<auto...> typename ValueWrapper>
		using iota = ValueWrapper<(I + Offset)...>;
	};

	//左闭右开区间 [Start, End)
	template<std::size_t Start, std::size_t End, template<auto...> typename ValueWrapper = value_list>
		requires (Start <= End)
	using iota = typename iota_impl<std::make_index_sequence<End - Start>>
		::template iota<Start, ValueWrapper>;

	template<typename IndexSequence> struct scalar_index_sequence_impl;
	template<std::size_t... I> struct scalar_index_sequence_impl<std::index_sequence<I...>>
	{
		template<template<auto...> typename ValueWrapper>
		using scalar_index_sequence = ValueWrapper<I...>;
	};

	template<std::size_t Count, template<auto...> typename ValueWrapper = value_list>
	using scalar_index_sequence = typename scalar_index_sequence_impl<std::make_index_sequence<Count>>
		::template scalar_index_sequence<ValueWrapper>;

}


//逻辑导向::工具箱
namespace logicwise::toolbox
{
	using detail::iota;
	using detail::scalar_index_sequence;

}
