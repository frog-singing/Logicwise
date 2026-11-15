// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/arrangement/type.h>
#include <logicwise/index/type.h>
#include <logicwise/semantics/guard/safe_integer_cast.h>
#include <logicwise/arrangement/arithmetic/combination.h>
#include <logicwise/arrangement/nullwise/null.h>
#include <logicwise/arrangement/elementwise/element.h>
#include <logicwise/arrangement/pairwise/multichoose_pair.h>
#include <cstddef> //用于 std::size_t
#include <cassert> //用于 assert
#include <concepts> //用于 std::integral，C++20标准


//逻辑维度::细节
namespace logicwise::detail
{
	//排布::逐多元组 arrangement::multipletwise================================================================================

	//多重组合多元组
	template<std::size_t Arity>
	struct multichoose_multiplet_impl : multipletwise_arrangement_tag
	{
		using type = multichoose_multiplet_impl;

		static constexpr std::size_t arity{ Arity };

		using extent_type = Extent1D;
		using index_trait = IndexTrait<arity>;
		using index_type = typename index_trait::index_type;
		using index_integer_type = int;



		static constexpr std::size_t index_count(extent_type extent) noexcept
		{
			const std::size_t n{ extent.i() };
			if (n == 0) { return 0; } // requires (arity >= 1)

			// 隔板法恒等式：((n, k)) = C(n + k - 1, k)
			return combination(n + arity - 1, arity);
		}


		/*
		static constexpr auto unrank(extent_type extent, std::size_t scalar_index) noexcept
		{
			assert(scalar_index < index_count(extent) && "[logicwise] Scalar index out of range.");

			// 双射映射：非严格递增序列 0 <= i_0 <= i_1 <= ... <= i_{k-1} < n
			// 一一对应于严格递增序列 0 <= c_0 < c_1 < ... < c_{k-1} < n + k - 1，其中 c_m = i_m + m
			const auto strict_index = combination_unrank(extent.i() + arity - 1, arity, scalar_index);

			index_type index{};
			for (std::size_t m{ 0 }; m < arity; ++m)
			{
				index[m] = strict_index[m] - m;
			}
			return index;
		}
		*/


		static constexpr auto unrank(extent_type extent, std::size_t scalar_index) noexcept
		{
			assert(scalar_index < index_count(extent) && "[logicwise] Scalar index out of range.");

			const std::size_t n{ extent.i() };
			index_type index{};

			// 初始总状态数为 ((n, arity)) = C(n + arity - 1, arity)
			// 通过逐步递推二项式系数，实现 O(n + arity) 线性时间内零临时数组直接解码
			std::size_t total_slots{ n + arity - 1 };
			std::size_t rem_k{ arity };
			std::size_t current_binom{ index_count(extent) }; // C(total_slots, rem_k)
			std::size_t current_val{ 0 };

			for (std::size_t m{ 0 }; m < arity; ++m)
			{
				// 计算当第 m 位取 current_val 时，剩余 rem_k - 1 位有多少种合法后缀：
				// 后缀数量为 C(total_slots - 1, rem_k - 1) = current_binom * rem_k / total_slots
				std::size_t suffix_count{ (current_binom * rem_k) / total_slots };

				while (scalar_index >= suffix_count)
				{
					scalar_index -= suffix_count;
					++current_val;

					// 候选值加 1 意味着可用槽位 total_slots 减少 1
					// 更新 current_binom = C(total_slots - 1, rem_k) = current_binom - suffix_count
					current_binom -= suffix_count;
					--total_slots;
					suffix_count = (current_binom * rem_k) / total_slots;
				}

				index[m] = current_val;

				// 锁定第 m 位为 current_val 后，进入下一位：槽位减 1，待选元素减 1
				current_binom = suffix_count;
				--total_slots;
				--rem_k;
			}

			return index;
		}


		static constexpr bool valid_index(extent_type extent, const index_type& index) noexcept
		{
			const std::size_t bound{ extent.i() };
			if (bound == 0) { return false; }

			// 非严格递增约束：0 <= index <= index <= ... <= index[arity - 1] < bound
			for (std::size_t i{ 1 }; i < arity; ++i)
			{
				if (index[i - 1] > index[i]) { return false; }
			}

			return index[arity - 1] < bound;
		}



		struct forward_index_traverser
		{
			const index_integer_type max_index;
			index_integer_type index_tail;
			index_type index{};

			forward_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr forward_index_traverser(extent_type extent) noexcept
				: max_index{ safe_integer_cast<index_integer_type>(extent.i()) - 1 }
				, index_tail{ 0 }
			{
				// 若 extent.i() == 0，max_index 为 -1，index_tail(0) > max_index(-1)，done() 立即为 true
				// index{} 已默认零初始化，无需额外填充循环
			}

			constexpr bool done() const noexcept { return index_tail > max_index; }

			constexpr const index_type& state() const noexcept
			{
				assert(!done() && index_tail >= 0 && "[logicwise] Accessing illegal index.");

				return index;
			}

			constexpr void step() noexcept //requires (arity >= 2)
			{
				// 不要用 index_tail < max_index，防止非法状态下穿透快速路径
				if (index_tail != max_index)
				{
					++index_tail;
					++index[arity - 1];
					return;
				}

				std::size_t position{ arity - 2 };

				// 寻找最右侧尚未达到右邻上限的位置 (非严格递增约束：index[pos] <= index[pos + 1])
				while (position > 0 && index[position] == index[position + 1])
				{
					--position;
				}

				const std::size_t index_current{ index[position] + 1 };

				// 从 position 开始向右全部平铺为 index_current
				for (std::size_t i{ position }; i < arity; ++i)
				{
					index[i] = index_current;
				}

				// 当最高位 (position == 0) 也触顶进位时，index_current == max_index + 1，触发 done()
				index_tail = static_cast<index_integer_type>(index_current);
			}
		};

		struct reverse_index_traverser
		{
			const std::size_t max_index;
			index_integer_type index_head;
			index_type index{};

			reverse_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr reverse_index_traverser(extent_type extent) noexcept
				: max_index{ extent.i() == 0 ? 0 : extent.i() - 1 }
				, index_head{ safe_integer_cast<index_integer_type>(extent.i()) - 1 }
			{
				// 若 extent.i() == 0，index_head 为 -1，done() 立即为 true，跳过无效填充
				if (index_head < 0) { return; }

				index.fill(max_index);
			}

			constexpr bool done() const noexcept { return index_head < 0; }

			constexpr const index_type& state() const noexcept
			{
				assert(!done() && "[logicwise] Accessing illegal index.");

				return index;
			}

			constexpr void step() noexcept //requires (arity >= 2)
			{
				// O(1) 热点快速路径：若末位大于左邻 (index[arity - 1] > index[arity - 2])，直接自减返回
				if (index[arity - 1] > index[arity - 2])
				{
					--index[arity - 1];
					return;
				}

				std::size_t position{ arity - 2 };

				// 寻找最右侧严格大于其左邻的位置 (index[position - 1] < index[position])
				while (position > 0 && index[position - 1] == index[position])
				{
					--position;
				}

				if (position == 0) { --index_head; }

				--index[position];

				// 将 position 右侧所有位置重新填满 max_index
				for (std::size_t i{ position + 1 }; i < arity; ++i)
				{
					index[i] = max_index;
				}
			}
		};



	};

	template<> struct multichoose_multiplet_impl<0> { using type = multipletwise_null<0>; };
	template<> struct multichoose_multiplet_impl<1> { using type = multipletwise_element; };
	template<> struct multichoose_multiplet_impl<2> { using type = multichoose_pair; };

	template<std::integral auto Arity> requires (Arity >= 0)
		using multichoose_multiplet =
		typename multichoose_multiplet_impl<static_cast<std::size_t>(Arity)>::type;

}
