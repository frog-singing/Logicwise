// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <concepts> //用于 std::default_initializable, std::constructible_from, std::same_as, std::convertible_to
#include <cstddef> //用于 std::size_t


//排布 arrangement================================================================================

//逻辑导向::开发套件::细节
namespace logicwise::devkit::detail
{
	//带有效索引特征排布约束
	template<typename Arrangement>
	concept ArrangementWithValidIndexTrait =
		(
			!(requires { Arrangement::arity; }) &&
			!(requires { Arrangement::index_trait::dimension; })
		) ||
		(
			requires
			{
				{ Arrangement::arity } -> std::convertible_to<std::size_t>;
				{ Arrangement::index_trait::dimension } -> std::convertible_to<std::size_t>;
			} &&
			Arrangement::arity == Arrangement::index_trait::dimension
		);

	//带规模验证器排布约束
	template<typename Arrangement>
	concept ArrangementWithExtentValidator =
		requires(typename Arrangement::extent_type extent)
	{
		{ Arrangement::valid_extent(extent) } noexcept -> std::same_as<bool>;
	};

	//带索引计数器排布
	template<typename Arrangement>
	concept ArrangementWithIndexCounter =
		requires(typename Arrangement::extent_type extent)
	{
		{ Arrangement::index_count(extent) } noexcept -> std::same_as<std::size_t>;
	};

	//带排名器排布
	template<typename Arrangement>
	concept ArrangementWithRanker =
		requires(typename Arrangement::extent_type extent, typename Arrangement::index_type index)
	{
		{ Arrangement::rank(extent, index) } noexcept -> std::same_as<std::size_t>;
	};

	//带反排名器排布
	template<typename Arrangement>
	concept ArrangementWithUnranker =
		requires(typename Arrangement::extent_type extent, std::size_t scalar_index)
	{
		{ Arrangement::unrank(extent, scalar_index) } noexcept -> std::same_as<typename Arrangement::index_type>;
	};

	//带索引验证器排布约束
	template<typename Arrangement>
	concept ArrangementWithIndexValidator =
		requires(typename Arrangement::extent_type extent, typename Arrangement::index_type index)
	{
		{ Arrangement::valid_index(extent, index) } noexcept -> std::same_as<bool>;
	};

	//基本索引遍历器约束
	template<typename Traverser, typename ExtentType, typename IndexType>
	concept BasicIndexTraverser =
		(!std::default_initializable<Traverser>) &&
		std::constructible_from<Traverser, ExtentType> &&
		requires(const Traverser const_traverser, Traverser traverser)
	{
		{ const_traverser.done() } noexcept -> std::same_as<bool>;
		{ const_traverser.state() } noexcept -> std::convertible_to<IndexType>;
		{ traverser.step() } noexcept;
	};

	//基本排布约束
	template<typename Arrangement>
	concept BasicArrangement = requires
	{
		typename Arrangement::extent_type;
		{ Arrangement::extent_type::dimension } -> std::convertible_to<std::size_t>;

		typename Arrangement::index_trait;
		typename Arrangement::index_type;
		typename Arrangement::forward_index_traverser;
		typename Arrangement::reverse_index_traverser;
		typename Arrangement::fast_index_traverser;
		typename Arrangement::light_index_traverser;
	} &&
		ArrangementWithValidIndexTrait<Arrangement> &&
		ArrangementWithIndexCounter<Arrangement> &&
		BasicIndexTraverser<
			typename Arrangement::forward_index_traverser,
			typename Arrangement::extent_type,
			typename Arrangement::index_type
		> &&
		BasicIndexTraverser<
			typename Arrangement::reverse_index_traverser,
			typename Arrangement::extent_type,
			typename Arrangement::index_type
		> &&
		BasicIndexTraverser<
			typename Arrangement::fast_index_traverser,
			typename Arrangement::extent_type,
			typename Arrangement::index_type
		> &&
		BasicIndexTraverser<
			typename Arrangement::light_index_traverser,
			typename Arrangement::extent_type,
			typename Arrangement::index_type
		>;

	//完备实体逐元素排布约束
	template<typename Arrangement>
	concept CompleteConcreteElementwiseArrangement =
		BasicArrangement<Arrangement> &&
		!(requires { Arrangement::arity; }) &&
		Arrangement::extent_type::dimension == 1 &&
		ArrangementWithUnranker<Arrangement> &&
		ArrangementWithIndexValidator<Arrangement>;

	//完备实体逐多元组排布约束
	template<typename Arrangement>
	concept CompleteConcreteMultipletwiseArrangement =
		BasicArrangement<Arrangement> &&
		requires{ { Arrangement::arity } -> std::convertible_to<std::size_t>; } &&
		Arrangement::extent_type::dimension == 1 &&
		ArrangementWithUnranker<Arrangement> &&
		ArrangementWithIndexValidator<Arrangement>;

	//完备实体多部排布约束
	template<typename Arrangement>
	concept CompleteConcreteMultipartiteArrangement =
		BasicArrangement<Arrangement> &&
		requires{ { Arrangement::arity } -> std::convertible_to<std::size_t>; } &&
		Arrangement::arity == Arrangement::extent_type::dimension &&
		ArrangementWithIndexValidator<Arrangement>;

	//完备虚拟多部排布约束
	template<typename Arrangement>
	concept CompleteVirtualMultipartiteArrangement =
		BasicArrangement<Arrangement> &&
		requires{ { Arrangement::arity } -> std::convertible_to<std::size_t>; } &&
		Arrangement::arity == Arrangement::extent_type::dimension;

}


//逻辑导向::开发套件::排布
namespace logicwise::devkit::arrangement
{
	using detail::BasicArrangement;
	using detail::CompleteConcreteElementwiseArrangement;
	using detail::CompleteConcreteMultipletwiseArrangement;
	using detail::CompleteConcreteMultipartiteArrangement;
	using detail::CompleteVirtualMultipartiteArrangement;

}
