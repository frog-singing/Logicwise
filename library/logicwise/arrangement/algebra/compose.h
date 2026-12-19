// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/exosuit.h>
#include <logicwise/arrangement/type.h>
#include <logicwise/arrangement/elementwise/element.h>
#include <cstddef> //用于 std::size_t
#include <cassert> //用于 assert


//逻辑导向::细节
namespace logicwise::detail
{
	//排布::代数 arrangement::algebra================================================================================

	//复合排布
	//通用管道复合内核：Left 为上游数据源排布，Right 为下游索引变换排布
	//注：Right 必须为 ElementwiseArrangement（确保输出尺度与索引映射一一对应）
	template<typename LeftArrangement, typename RightArrangement>
	struct composed_arrangement
	{
		using extent_type	= typename LeftArrangement::extent_type;
		using index_trait	= typename LeftArrangement::index_trait;
		using index_type	= typename LeftArrangement::index_type;

		static constexpr bool valid_extent(const extent_type& extent) noexcept
			requires requires { { LeftArrangement::valid_extent(extent) } noexcept -> std::same_as<bool>; }
		{
			return LeftArrangement::valid_extent(extent);
		}

		template<extent_type Extent>
			requires requires { { LeftArrangement::template ValidExtent<Extent> } -> std::same_as<bool>; }
		static constexpr bool ValidExtent = LeftArrangement::template ValidExtent<Extent>;

		static constexpr std::size_t index_count(const extent_type& extent) noexcept
		{
			return RightArrangement::index_count(Extent1D{ LeftArrangement::index_count(extent) });
		}

		static constexpr auto unrank(const extent_type& extent, std::size_t scalar_index) noexcept
			requires requires {
				{ LeftArrangement::unrank(extent, scalar_index) } noexcept -> std::same_as<index_type>;
				{ RightArrangement::unrank(Extent1D{ 0 }, scalar_index) } noexcept -> std::same_as<std::size_t>;
			}
		{
			const Extent1D inner_extent{ LeftArrangement::index_count(extent) };
			return LeftArrangement::unrank(extent, RightArrangement::unrank(inner_extent, scalar_index));
		}

		static constexpr bool valid_index(const extent_type& extent, const index_type& index) noexcept
			requires requires {
				{ LeftArrangement::valid_index(extent, index) } noexcept -> std::same_as<bool>;
				{ LeftArrangement::rank(extent, index) } noexcept -> std::same_as<std::size_t>;
				{ RightArrangement::valid_index(Extent1D{ 0 }, std::size_t{ 0 }) } noexcept -> std::same_as<bool>;
			}
		{
			if (!LeftArrangement::valid_index(extent, index)) { return false; }
			const Extent1D inner_extent{ LeftArrangement::index_count(extent) };
			return RightArrangement::valid_index(inner_extent, LeftArrangement::rank(extent, index));
		}

		static constexpr std::size_t rank(const extent_type& extent, const index_type& index) noexcept
			requires requires {
				{ LeftArrangement::rank(extent, index) } noexcept -> std::same_as<std::size_t>;
				{ RightArrangement::rank(Extent1D{ 0 }, std::size_t{ 0 }) } noexcept -> std::same_as<std::size_t>;
			}
		{
			const Extent1D inner_extent{ LeftArrangement::index_count(extent) };
			return RightArrangement::rank(inner_extent, LeftArrangement::rank(extent, index));
		}

		struct forward_index_traverser
		{
			extent_type extent;
			typename RightArrangement::forward_index_traverser right_traverser;

			forward_index_traverser() = delete;

			explicit constexpr forward_index_traverser(const extent_type& target_extent) noexcept
				: extent{ target_extent }
				, right_traverser{ Extent1D{ LeftArrangement::index_count(target_extent) } }
			{}

			constexpr bool done() const noexcept { return right_traverser.done(); }

			constexpr auto state() const noexcept
			{
				assert(!done() && "[logicwise] Accessing illegal index.");
				return LeftArrangement::unrank(extent, right_traverser.state());
			}

			constexpr void step() noexcept { right_traverser.step(); }
		};

		struct reverse_index_traverser
		{
			extent_type extent;
			typename RightArrangement::reverse_index_traverser right_traverser;

			reverse_index_traverser() = delete;

			explicit constexpr reverse_index_traverser(const extent_type& target_extent) noexcept
				: extent{ target_extent }
				, right_traverser{ Extent1D{ LeftArrangement::index_count(target_extent) } }
			{}

			constexpr bool done() const noexcept { return right_traverser.done(); }

			constexpr auto state() const noexcept
			{
				assert(!done() && "[logicwise] Accessing illegal index.");
				return LeftArrangement::unrank(extent, right_traverser.state());
			}

			constexpr void step() noexcept { right_traverser.step(); }
		};

		using fast_index_traverser	= forward_index_traverser;
		using light_index_traverser	= forward_index_traverser;

	};

	//--------------------------------------------------------------------------------

	template<typename LeftArrangement, typename RightArrangement>
	struct elementwise_composed_arrangement
		: composed_arrangement<LeftArrangement, RightArrangement>
		, elementwise_arrangement_tag
	{};

	template<typename LeftArrangement, typename RightArrangement>
	struct multipletwise_composed_arrangement
		: composed_arrangement<LeftArrangement, RightArrangement>
		, multipletwise_arrangement_tag
	{
		static constexpr std::size_t arity{ LeftArrangement::arity };
	};

	template<typename LeftArrangement, typename RightArrangement>
	struct bipartite_composed_arrangement
		: composed_arrangement<LeftArrangement, RightArrangement>
		, bipartite_arrangement_tag
	{
		static constexpr std::size_t arity{ 2 };
	};

	template<ArrangementWithPadding LeftArrangement, typename RightArrangement>
	struct bipartite_composed_arrangement<LeftArrangement, RightArrangement>
		: composed_arrangement<LeftArrangement, RightArrangement>
		, bipartite_arrangement_tag
		, arrangement_with_padding_tag
	{
		static constexpr std::size_t arity{ 2 };
	};

	template<typename LeftArrangement, typename RightArrangement>
	struct multipartite_composed_arrangement
		: multipartite_arrangement_tag
		, uninstantiated_arrangement_tag
	{
		template<std::size_t Arity>
		struct arrangement
			: composed_arrangement<typename LeftArrangement::template arrangement<Arity>, RightArrangement>
			, multipartite_arrangement_tag
		{
			static constexpr std::size_t arity{ Arity };
		};
	};

	template<ArrangementWithPadding LeftArrangement, typename RightArrangement>
	struct multipartite_composed_arrangement<LeftArrangement, RightArrangement>
		: multipartite_arrangement_tag
		, uninstantiated_arrangement_tag
		, arrangement_with_padding_tag
	{
		template<std::size_t Arity>
		struct arrangement
			: composed_arrangement<typename LeftArrangement::template arrangement<Arity>, RightArrangement>
			, multipartite_arrangement_tag
			, arrangement_with_padding_tag
		{
			static constexpr std::size_t arity{ Arity };
		};
	};

	//--------------------------------------------------------------------------------

	template<typename LeftArrangement, typename RightArrangement>
	struct compose_arrangement_impl
	{
		static_assert(typewise::error_context<LeftArrangement, RightArrangement>,
			"[logicwise] Incompatible Arrangement composition.");
	};

	// 1. 恒等元消除律（Identity Reduction）
	template<>
	struct compose_arrangement_impl<element, element>
	{
		using type = element;
	};

	template<typename RightArrangement>
		requires (ElementwiseArrangement<RightArrangement> || MultipletwiseArrangement<RightArrangement>)
	struct compose_arrangement_impl<element, RightArrangement>
	{
		using type = RightArrangement;
	};

	template<Arrangement LeftArrangement>
	struct compose_arrangement_impl<LeftArrangement, element>
	{
		using type = LeftArrangement;
	};

	// 2. 常规维度分派（任意排布 | 逐元素排布）
	template<ElementwiseArrangement LeftArrangement, ElementwiseArrangement RightArrangement>
	struct compose_arrangement_impl<LeftArrangement, RightArrangement>
	{
		using type = elementwise_composed_arrangement<LeftArrangement, RightArrangement>;
	};

	template<MultipletwiseArrangement LeftArrangement, ElementwiseArrangement RightArrangement>
	struct compose_arrangement_impl<LeftArrangement, RightArrangement>
	{
		using type = multipletwise_composed_arrangement<LeftArrangement, RightArrangement>;
	};

	template<BipartiteArrangement LeftArrangement, ElementwiseArrangement RightArrangement>
	struct compose_arrangement_impl<LeftArrangement, RightArrangement>
	{
		using type = bipartite_composed_arrangement<LeftArrangement, RightArrangement>;
	};

	template<UninstantiatedMultipartiteArrangement LeftArrangement, ElementwiseArrangement RightArrangement>
	struct compose_arrangement_impl<LeftArrangement, RightArrangement>
	{
		using type = multipartite_composed_arrangement<LeftArrangement, RightArrangement>;
	};

	//--------------------------------------------------------------------------------

	template<typename LeftArrangement, typename RightArrangement>
	using compose_arrangement = typename compose_arrangement_impl<LeftArrangement, RightArrangement>::type;

	//运算符 left_arrangement | right_arrangement 重载，按值传递来剥离 cvref
	template<Arrangement LeftArrangement, Arrangement RightArrangement>
	constexpr auto operator|(LeftArrangement, RightArrangement) noexcept
	{
		return compose_arrangement<LeftArrangement, RightArrangement>{};
	}

}
