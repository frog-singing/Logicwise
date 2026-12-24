// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/exosuit.h>
#include <logicwise/arrangement/type.h>
#include <logicwise/arrangement/elementwise/element.h>
#include "constraint.h"
#include <cstddef> //用于 std::size_t
#include <cassert> //用于 assert


//逻辑导向::细节
namespace logicwise::detail
{
	//排布::代数 arrangement::algebra================================================================================

	//复合排布
	// LeftArrangement 为上游数据源排布，RightArrangement 为下游索引变换排布
	template<typename LeftArrangement, typename RightArrangement>
	struct composed_arrangement
	{
		static_assert(typewise::error_context<LeftArrangement, RightArrangement>,
			"[logicwise] Incompatible arrangements for composition.");
	};

	template<typename LeftArrangement, ElementwiseArrangement RightArrangement>
	struct composed_arrangement<LeftArrangement, RightArrangement>
	{
		using extent_type	= typename LeftArrangement::extent_type;
		using index_trait	= typename LeftArrangement::index_trait;
		using index_type	= typename LeftArrangement::index_type;

		static constexpr bool valid_extent(const extent_type& extent) noexcept
			requires ArrangementWithExtentValidator<LeftArrangement> ||
				ArrangementWithExtentValidator<RightArrangement>
		{
			if constexpr (ArrangementWithExtentValidator<LeftArrangement>)
			{
				if (!LeftArrangement::valid_extent(extent)) { return false; }
			}

			if constexpr (ArrangementWithExtentValidator<RightArrangement>)
			{
				const Extent1D middle_extent{ LeftArrangement::index_count(extent) };

				if (!RightArrangement::valid_extent(middle_extent)) { return false; }
			}

			return true;
		}

		template<extent_type Extent>
			requires ArrangementWithExtentValidator<LeftArrangement> ||
				ArrangementWithExtentValidator<RightArrangement>
		static constexpr bool ValidExtent = []{
			if constexpr (ArrangementWithExtentValidator<LeftArrangement>)
			{
				if (!LeftArrangement::template ValidExtent<Extent>) { return false; }
			}

			if constexpr (ArrangementWithExtentValidator<RightArrangement>)
			{
				static constexpr Extent1D MiddleExtent{ LeftArrangement::index_count(Extent) };

				if (!RightArrangement::template ValidExtent<MiddleExtent>) { return false; }
			}

			return true;
		}();

		static constexpr std::size_t index_count(const extent_type& extent) noexcept
		{
			const Extent1D middle_extent{ LeftArrangement::index_count(extent) };
			return RightArrangement::index_count(middle_extent);
		}

		static constexpr auto unrank(const extent_type& extent, std::size_t scalar_index) noexcept
			requires ArrangementWithUnranker<LeftArrangement> &&
				ArrangementWithUnranker<RightArrangement>
		{
			const Extent1D middle_extent{ LeftArrangement::index_count(extent) };
			return LeftArrangement::unrank(extent, RightArrangement::unrank(middle_extent, scalar_index));
		}

		static constexpr bool valid_index(const extent_type& extent, const index_type& index) noexcept
			requires ArrangementWithExtentValidator<LeftArrangement> &&
				ArrangementWithExtentValidator<RightArrangement> &&
				ArrangementWithRanker<LeftArrangement>
		{
			if (!LeftArrangement::valid_index(extent, index)) { return false; }
			const Extent1D middle_extent{ LeftArrangement::index_count(extent) };
			return RightArrangement::valid_index(middle_extent, LeftArrangement::rank(extent, index));
		}

		static constexpr bool valid_index(const extent_type& extent, const index_type& index) noexcept
			requires ArrangementWithExtentValidator<LeftArrangement> &&
				ArrangementWithExtentValidator<RightArrangement> &&
				(!ArrangementWithRanker<LeftArrangement>)
		{
			if (!LeftArrangement::valid_index(extent, index)) { return false; }

			using LeftTraverserType = typename LeftArrangement::forward_index_traverser;

			const Extent1D middle_extent{ LeftArrangement::index_count(extent) };
			std::size_t left_rank{ 0 };

			for (LeftTraverserType left_traverser{ extent }; !left_traverser.done(); left_traverser.step())
			{
				if (left_traverser.state() == index &&
					RightArrangement::valid_index(middle_extent, left_rank))
				{
					return true;
				}

				++left_rank;
			}

			return false;
		}

		static constexpr std::size_t rank(const extent_type& extent, const index_type& index) noexcept
			requires ArrangementWithRanker<LeftArrangement> &&
				ArrangementWithRanker<RightArrangement>
		{
			const Extent1D middle_extent{ LeftArrangement::index_count(extent) };
			return RightArrangement::rank(middle_extent, LeftArrangement::rank(extent, index));
		}

		template<typename RightTraverserType>
		struct uniform_index_traverser
		{
			const extent_type extent;
			RightTraverserType right_traverser;

			uniform_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr uniform_index_traverser(const extent_type& extent) noexcept
				: extent{ extent }
				, right_traverser{ Extent1D{ LeftArrangement::index_count(extent) } }
			{}

			constexpr bool done() const noexcept { return right_traverser.done(); }

			constexpr auto state() const noexcept
			{
				if constexpr (ArrangementWithUnranker<LeftArrangement>)
				{
					assert(!done() && "[logicwise] Accessing illegal index.");
					return LeftArrangement::unrank(extent, right_traverser.state());
				}
				else
				{
					assert(false && "[logicwise] Accessing illegal index.");
					return index_type{};
				}
			}

			constexpr void step() noexcept { right_traverser.step(); }
		};

		using forward_index_traverser =
			uniform_index_traverser<typename RightArrangement::forward_index_traverser>;

		using reverse_index_traverser =
			uniform_index_traverser<typename RightArrangement::reverse_index_traverser>;

		using fast_index_traverser =
			uniform_index_traverser<typename RightArrangement::fast_index_traverser>;

		using light_index_traverser =
			uniform_index_traverser<typename RightArrangement::light_index_traverser>;

	};

	template<ElementwiseArrangement LeftArrangement, MultipletwiseArrangement RightArrangement>
	struct composed_arrangement<LeftArrangement, RightArrangement>
	{
		using extent_type	= typename LeftArrangement::extent_type;
		using index_trait	= typename RightArrangement::index_trait;
		using index_type	= typename RightArrangement::index_type;

		static constexpr std::size_t arity{ RightArrangement::arity };

		static constexpr bool valid_extent(const extent_type& extent) noexcept
			requires ArrangementWithExtentValidator<LeftArrangement> ||
				ArrangementWithExtentValidator<RightArrangement>
		{
			if constexpr (ArrangementWithExtentValidator<LeftArrangement>)
			{
				if (!LeftArrangement::valid_extent(extent)) { return false; }
			}

			if constexpr (ArrangementWithExtentValidator<RightArrangement>)
			{
				const Extent1D middle_extent{ LeftArrangement::index_count(extent) };

				if (!RightArrangement::valid_extent(middle_extent)) { return false; }
			}

			return true;
		}

		template<extent_type Extent>
			requires ArrangementWithExtentValidator<LeftArrangement> ||
				ArrangementWithExtentValidator<RightArrangement>
		static constexpr bool ValidExtent = []{
			if constexpr (ArrangementWithExtentValidator<LeftArrangement>)
			{
				if (!LeftArrangement::template ValidExtent<Extent>) { return false; }
			}

			if constexpr (ArrangementWithExtentValidator<RightArrangement>)
			{
				static constexpr Extent1D MiddleExtent{ LeftArrangement::index_count(Extent) };

				if (!RightArrangement::template ValidExtent<MiddleExtent>) { return false; }
			}

			return true;
		}();

		static constexpr std::size_t index_count(const extent_type& extent) noexcept
		{
			const Extent1D middle_extent{ LeftArrangement::index_count(extent) };
			return RightArrangement::index_count(middle_extent);
		}

		static constexpr auto unrank(const extent_type& extent, std::size_t scalar_index) noexcept
			requires ArrangementWithUnranker<LeftArrangement> &&
				ArrangementWithUnranker<RightArrangement>
		{
			const Extent1D middle_extent{ LeftArrangement::index_count(extent) };
			const auto middle_index{ RightArrangement::unrank(middle_extent, scalar_index) };

			index_type result{};
			for (std::size_t i{ 0 }; i < arity; ++i)
			{
				result[i] = LeftArrangement::unrank(extent, middle_index[i]);
			}

			return result;
		}

		static constexpr bool valid_index(const extent_type& extent, const index_type& index) noexcept
			requires ArrangementWithExtentValidator<LeftArrangement> &&
				ArrangementWithExtentValidator<RightArrangement> &&
				ArrangementWithRanker<LeftArrangement>
		{
			index_type middle_index{};
			for (std::size_t i{ 0 }; i < arity; ++i)
			{
				if (!LeftArrangement::valid_index(extent, index[i])) { return false; }
				middle_index[i] = LeftArrangement::rank(extent, index[i]);
			}

			const Extent1D middle_extent{ LeftArrangement::index_count(extent) };
			return RightArrangement::valid_index(middle_extent, middle_index);
		}

		static constexpr bool valid_index(const extent_type& extent, const index_type& index) noexcept
			requires ArrangementWithExtentValidator<LeftArrangement> &&
				ArrangementWithExtentValidator<RightArrangement> &&
				(!ArrangementWithRanker<LeftArrangement>)
		{
			for (std::size_t i{ 0 }; i < arity; ++i)
			{
				if (!LeftArrangement::valid_index(extent, index[i])) { return false; }
			}

			using LeftTraverserType = typename LeftArrangement::forward_index_traverser;

			index_type middle_index{};
			std::array<bool, arity> found{};
			std::size_t found_count{ 0 };
			std::size_t left_rank{ 0 };

			for (LeftTraverserType left_traverser{ extent }; !left_traverser.done(); left_traverser.step())
			{
				const std::size_t current_state{ left_traverser.state() };

				for (std::size_t i{ 0 }; i < arity; ++i)
				{
					if (!found[i] && current_state == index[i])
					{
						middle_index[i] = left_rank;
						found[i] = true;
						++found_count;
					}
				}

				if (found_count == arity) { break; }
				++left_rank;
			}

			if (found_count != arity) { return false; }

			const Extent1D middle_extent{ LeftArrangement::index_count(extent) };
			return RightArrangement::valid_index(middle_extent, middle_index);
		}

		static constexpr std::size_t rank(const extent_type& extent, const index_type& index) noexcept
			requires ArrangementWithRanker<LeftArrangement> &&
				ArrangementWithRanker<RightArrangement>
		{
			index_type middle_index{};
			for (std::size_t i{ 0 }; i < arity; ++i)
			{
				middle_index[i] = LeftArrangement::rank(extent, index[i]);
			}

			const Extent1D middle_extent{ LeftArrangement::index_count(extent) };
			return RightArrangement::rank(middle_extent, middle_index);
		}

		template<typename RightTraverserType>
		struct uniform_index_traverser
		{
			const extent_type extent;
			RightTraverserType right_traverser;

			uniform_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr uniform_index_traverser(const extent_type& extent) noexcept
				: extent{ extent }
				, right_traverser{ Extent1D{ LeftArrangement::index_count(extent) } }
			{}

			constexpr bool done() const noexcept { return right_traverser.done(); }

			constexpr auto state() const noexcept
			{
				if constexpr (ArrangementWithUnranker<LeftArrangement>)
				{
					assert(!done() && "[logicwise] Accessing illegal index.");

					const auto& middle_index{ right_traverser.state() };
					index_type result{};

					for (std::size_t i{ 0 }; i < arity; ++i)
					{
						result[i] = LeftArrangement::unrank(extent, middle_index[i]);
					}

					return result;
				}
				else
				{
					assert(false && "[logicwise] Accessing illegal index.");
					return index_type{};
				}
			}

			constexpr void step() noexcept { right_traverser.step(); }
		};

		using forward_index_traverser =
			uniform_index_traverser<typename RightArrangement::forward_index_traverser>;

		using reverse_index_traverser =
			uniform_index_traverser<typename RightArrangement::reverse_index_traverser>;

		using fast_index_traverser =
			uniform_index_traverser<typename RightArrangement::fast_index_traverser>;

		using light_index_traverser =
			uniform_index_traverser<typename RightArrangement::light_index_traverser>;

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
		static constexpr std::size_t arity = []{
			if constexpr (MultipletwiseArrangement<LeftArrangement>)
			{
				return LeftArrangement::arity;
			}
			else { return RightArrangement::arity; }
		}();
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
			"[logicwise] Incompatible arrangements for composition.");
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

	// 3. 常规维度分派（逐元素排布 | 逐多元组排布）
	template<ElementwiseArrangement LeftArrangement, MultipletwiseArrangement RightArrangement>
	struct compose_arrangement_impl<LeftArrangement, RightArrangement>
	{
		using type = multipletwise_composed_arrangement<LeftArrangement, RightArrangement>;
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
