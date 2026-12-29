// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/exosuit.h>
#include <logicwise/index/type.h>
#include <logicwise/arrangement/type.h>
#include <logicwise/arrangement/elementwise/element.h>
#include "constraint.h"
#include <memory> //用于 std::destroy_at, std::construct_at
#include <cstddef> //用于 std::size_t
#include <utility> //用于 std::index_sequence, std::make_index_sequence
#include <array> //用于 std::array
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

	//--------------------------------------------------------------------------------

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
			requires ArrangementWithIndexValidator<LeftArrangement> &&
				ArrangementWithIndexValidator<RightArrangement> &&
				ArrangementWithRanker<LeftArrangement>
		{
			if (!LeftArrangement::valid_index(extent, index)) { return false; }
			const Extent1D middle_extent{ LeftArrangement::index_count(extent) };
			return RightArrangement::valid_index(middle_extent, LeftArrangement::rank(extent, index));
		}

		static constexpr bool valid_index(const extent_type& extent, const index_type& index) noexcept
			requires ArrangementWithIndexValidator<LeftArrangement> &&
				ArrangementWithIndexValidator<RightArrangement> &&
				(!ArrangementWithRanker<LeftArrangement>)
		{
			if (!LeftArrangement::valid_index(extent, index)) { return false; }

			using LeftTraverserType = typename LeftArrangement::forward_index_traverser;

			const Extent1D middle_extent{ LeftArrangement::index_count(extent) };
			std::size_t left_rank{ 0 }; //等价于 middle_index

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
					static_assert(typewise::error_context<LeftArrangement>,
						"[logicwise] Accessing illegal index.");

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

	template<ElementwiseArrangement LeftArrangement, MultipletwiseArrangement RightArrangement>
	struct composed_arrangement<LeftArrangement, RightArrangement>
	{
		using extent_type	= typename LeftArrangement::extent_type;
		using index_trait	= typename RightArrangement::index_trait;
		using index_type	= typename RightArrangement::index_type;

		static constexpr std::size_t arity{ RightArrangement::arity };

		static constexpr bool valid_extent(extent_type extent) noexcept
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

		static constexpr std::size_t index_count(extent_type extent) noexcept
		{
			const Extent1D middle_extent{ LeftArrangement::index_count(extent) };
			return RightArrangement::index_count(middle_extent);
		}

		static constexpr auto unrank(extent_type extent, std::size_t scalar_index) noexcept
			requires ArrangementWithUnranker<LeftArrangement> &&
				ArrangementWithUnranker<RightArrangement>
		{
			const Extent1D middle_extent{ LeftArrangement::index_count(extent) };
			const index_type middle_index{ RightArrangement::unrank(middle_extent, scalar_index) };

			index_type index{};

			for (std::size_t i{ 0 }; i < arity; ++i)
			{
				index[i] = LeftArrangement::unrank(extent, middle_index[i]);
			}

			return index;
		}

		static constexpr bool valid_index(extent_type extent, const index_type& index) noexcept
			requires ArrangementWithIndexValidator<LeftArrangement> &&
				ArrangementWithIndexValidator<RightArrangement> &&
				ArrangementWithRanker<LeftArrangement>
		{
			index_type middle_index{};

			for (std::size_t i{ 0 }; i < arity; ++i)
			{
				const auto index_current{ index[i] };
				if (!LeftArrangement::valid_index(extent, index_current)) { return false; }
				middle_index[i] = LeftArrangement::rank(extent, index_current);
			}

			const Extent1D middle_extent{ LeftArrangement::index_count(extent) };
			return RightArrangement::valid_index(middle_extent, middle_index);
		}

		static constexpr bool valid_index(extent_type extent, const index_type& index) noexcept
			requires ArrangementWithIndexValidator<LeftArrangement> &&
				ArrangementWithIndexValidator<RightArrangement> &&
				(!ArrangementWithRanker<LeftArrangement>)
		{
			for (std::size_t i{ 0 }; i < arity; ++i)
			{
				if (!LeftArrangement::valid_index(extent, index[i])) { return false; }
			}

			const Extent1D middle_extent{ LeftArrangement::index_count(extent) };

			//特判 arity == 0 的边界情况
			if constexpr (arity == 0)
			{
				return RightArrangement::valid_index(middle_extent, index_type{});
			}
			else
			{
				using LeftTraverserType = typename LeftArrangement::forward_index_traverser;

				// 1. 初始化 arity 个密码锁转轮
				auto wheel_array = [&] <std::size_t... I> (std::index_sequence<I...>) {
					return std::array<LeftTraverserType, arity>{ ((void)I, LeftTraverserType{ extent })... };
				}(std::make_index_sequence<arity>{});

				//当前密码组合
				index_type middle_index{};

				//辅助 lambda：将第 position 个转轮卡在当前区间的合法刻度上
				auto snap_wheel = [&] (std::size_t position) noexcept {
					for (auto& wheel{ wheel_array[position] }; !wheel.done(); wheel.step())
					{
						if (wheel.state() == index[position])
						{
							return true; //转轮停在匹配刻度
						}

						++middle_index[position];
					}

					return false; //转轮已超过最后刻度
				};

				// 2. 将所有转轮初始化为各自的首个合法刻度
				for (std::size_t i{ 0 }; i < arity; ++i)
				{
					if (!snap_wheel(i))
					{
						return false; //只要有任意无法卡住的转轮，整体必然非法
					}
				}

				// 3. 暴力破解密码锁
				while (true)
				{
					if (RightArrangement::valid_index(middle_extent, middle_index))
					{
						return true; //找到一组合法组合即返回
					}

					//从最低位（最右侧转轮）开始尝试拨动到下一个合法刻度
					std::size_t position{ arity - 1 }; // arity >= 1

					while (true)
					{
						//当前转轮进入下一区间
						wheel_array[position].step();
						++middle_index[position];

						if (snap_wheel(position)) { break; } //当前位进位成功
						if (position == 0) { return false; } //已结束遍历

						//当前位进位失败，相邻高位继续尝试进位
						//由于 LeftTraverserType 可能存在运行时 const 成员变量使得默认 operator= 被删除
						//不能使用 wheel_array[position] = LeftTraverserType{ extent };
						//需要改用 destroy_at, construct_at 组合
						std::destroy_at(&wheel_array[position]);
						std::construct_at(&wheel_array[position], extent);
						middle_index[position] = 0;
						(void)snap_wheel(position);
						--position;
					}
				}
			}
		}

		static constexpr std::size_t rank(extent_type extent, const index_type& index) noexcept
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

			explicit constexpr uniform_index_traverser(extent_type extent) noexcept
				: extent{ extent }
				, right_traverser{ Extent1D{ LeftArrangement::index_count(extent) } }
			{}

			constexpr bool done() const noexcept { return right_traverser.done(); }

			constexpr auto state() const noexcept
			{
				if constexpr (ArrangementWithUnranker<LeftArrangement>)
				{
					assert(!done() && "[logicwise] Accessing illegal index.");

					const index_type& middle_index{ right_traverser.state() };
					index_type index{};

					for (std::size_t i{ 0 }; i < arity; ++i)
					{
						index[i] = LeftArrangement::unrank(extent, middle_index[i]);
					}

					return index;
				}
				else
				{
					static_assert(typewise::error_context<LeftArrangement>,
						"[logicwise] Accessing illegal index.");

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

	//================================================================================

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

	template<ElementwiseArrangement LeftArrangement, MultipletwiseArrangement RightArrangement>
	struct multipletwise_composed_arrangement<LeftArrangement, RightArrangement>
		: composed_arrangement<LeftArrangement, RightArrangement>
		, multipletwise_arrangement_tag
	{
		// composed_arrangement 已提供 arity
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

	//================================================================================

	template<typename LeftArrangement, typename RightArrangement>
	struct compose_arrangement_impl
	{
		static_assert(typewise::error_context<LeftArrangement, RightArrangement>,
			"[logicwise] Incompatible arrangements for composition.");
	};

	// 1. 恒等元消除律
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

	// 2. 常规计算（任意排布 | 逐元素排布）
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

	// 3. 常规计算（逐元素排布 | 逐多元组排布）
	template<ElementwiseArrangement LeftArrangement, MultipletwiseArrangement RightArrangement>
	struct compose_arrangement_impl<LeftArrangement, RightArrangement>
	{
		using type = multipletwise_composed_arrangement<LeftArrangement, RightArrangement>;
	};

	//================================================================================

	template<typename LeftArrangement, typename RightArrangement>
	using compose_arrangement = typename compose_arrangement_impl<LeftArrangement, RightArrangement>::type;

	//运算符 left_arrangement | right_arrangement 重载，按值传递来剥离 cvref
	template<Arrangement LeftArrangement, Arrangement RightArrangement>
	constexpr auto operator|(LeftArrangement, RightArrangement) noexcept
	{
		return compose_arrangement<LeftArrangement, RightArrangement>{};
	}

}
