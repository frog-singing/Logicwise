// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/arrangement/type.h>
#include <logicwise/index/type.h>
#include <logicwise/arrangement/arithmetic/permutation.h>
#include <logicwise/arrangement/nullwise/null.h>
#include <logicwise/arrangement/elementwise/element.h>
#include <logicwise/arrangement/pairwise/permutation_pair.h>
#include <cstddef> //用于 std::size_t
#include <limits> //用于 std::numeric_limits
#include <cassert> //用于 assert
#include <concepts> //用于 std::integral，C++20标准


//逻辑导向::细节
namespace logicwise::detail
{
	//排布::逐多元组 arrangement::multipletwise================================================================================

	//排列多元组
	//主模板中 Arity 至少为 2
	template<std::size_t Arity>
	struct permutation_multiplet_impl : multipletwise_arrangement_tag
	{
		using type = permutation_multiplet_impl;

		static constexpr std::size_t arity{ Arity };

		using extent_type = Extent1D;
		using index_trait = IndexTrait<arity>;
		using index_type = typename index_trait::index_type;

		static constexpr std::size_t MaxPosition{ arity - 1 }; // arity >= 1

		static constexpr std::size_t index_count(extent_type extent) noexcept
		{
			return permutation(extent.i(), arity);
		}

		static constexpr auto unrank(extent_type extent, std::size_t scalar_index) noexcept
		{
			assert(scalar_index < index_count(extent) && "[logicwise] Scalar index out of range.");

			const std::size_t extent_i{ extent.i() };
			index_type index{};
			std::size_t remaining_index_count{ scalar_index };

			//求 index 的莱默码 ‌Lehmer code，即每一位上的数字 digit 在可选数字中的序数 ordinal（从 0 开始）
			for (std::size_t i{ 0 }; i < arity; ++i)
			{
				std::size_t current_base{ permutation(extent_i - i - 1, arity - i - 1) }; //混合进制当前位的底数
				index[i] = remaining_index_count / current_base;
				remaining_index_count %= current_base;

				//已命中 index，后续莱默码均为 0
				if (remaining_index_count == 0) { break; }
			}

			//莱默码解码，逆序对后续元素施加不对称约束，大于或等于的元素被垫高一层，小于的元素不受影响
			//该层即为对角超平面 x_a = x_b (0 <= a < b < arity)
			for (std::size_t i{ arity - 1 }; i > 0; --i) // arity >= 1
			{
				std::size_t current_baseline{ index[i - 1] };

				for (std::size_t j{ i }; j < arity; ++j)
				{
					std::size_t& candidate{ index[j] };

					if (current_baseline <= candidate) { ++candidate; }
				}
			}

			return index;
		}

		static constexpr bool valid_index(extent_type extent, const index_type& index) noexcept
		{
			const std::size_t extent_i{ extent.i() };

			for (std::size_t i{ 0 }; i < arity; ++i)
			{
				std::size_t index_current{ index[i] };

				if (index_current >= extent_i) { return false; }

				for (std::size_t j{ i + 1 }; j < arity; ++j)
				{
					if (index_current == index[j]) { return false; }
				}
			}

			return true;
		}



		static constexpr std::size_t rank(extent_type extent, const index_type& index) noexcept
		{
			assert(valid_index(extent, index) && "[logicwise] Index out of range.");

			const std::size_t extent_i{ extent.i() };
			std::size_t scalar_index{ 0 };

			// 莱默码编码：统计每位右侧（或已出现元素中）比当前 digit 小的可用数字序数
			for (std::size_t i{ 0 }; i < arity; ++i)
			{
				std::size_t current_digit{ index[i] };
				std::size_t lehmer_digit{ current_digit };

				// 减去在当前位之前已经使用过、且小于 current_digit 的数字个数
				for (std::size_t j{ 0 }; j < i; ++j)
				{
					if (index[j] < current_digit) { --lehmer_digit; }
				}

				if (lehmer_digit > 0)
				{
					const std::size_t current_base{ permutation(extent_i - i - 1, arity - i - 1) };
					scalar_index += lehmer_digit * current_base;
				}
			}

			return scalar_index;
		}



		struct forward_index_traverser
		{
			const std::size_t max_index;
			std::size_t step_position{ arity }; // > MaxPosition 表示当前 index 无后继
			index_type index{};
			
			//从小到大排列
			//不存储 index_tail，改为末尾存哨兵 extent_i 用于 index_tail 的 step
			//仅用于部分排列
			index_type used_digit_sequence{};
			
			// index_tail 所在的连续区间上界在 used_digit_sequence 中的序号
			//数值仅用于部分排列
			// > MaxPosition 表示当前 index 无效
			std::size_t index_tail_ceiling_ordinal{ arity };

			forward_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr forward_index_traverser(extent_type extent) noexcept
				: max_index{ extent.i() - 1 }
			{
				const std::size_t extent_i{ extent.i() };

				if (extent_i < arity) { return; }

				index_tail_ceiling_ordinal = MaxPosition; //当前 index 有效，arity >= 1

				for (std::size_t i{ 0 }; i < arity; ++i)
				{
					index[i] = i;
				}

				if (max_index == MaxPosition) //全排列
				{
					step_position = MaxPosition - 1; // arity >= 2
				}
				else //部分排列
				{
					for (std::size_t i{ 0 }; i < MaxPosition; ++i)
					{
						used_digit_sequence[i] = i;
					}

					used_digit_sequence[MaxPosition] = extent_i;
					step_position = MaxPosition; //若初始 index 有效，则总是有后继，arity >= 1
				}
			}

			constexpr bool done() const noexcept { return index_tail_ceiling_ordinal > MaxPosition; }

			constexpr const index_type& state() const noexcept
			{
				assert(!done() && "[logicwise] Accessing illegal index.");

				return index;
			}

			constexpr void step() noexcept
			{
				// step_position > MaxPosition 表示当前 index 无后继
				// index_tail_ceiling_ordinal > MaxPosition 表示当前 index 无效
				if (step_position > MaxPosition) { index_tail_ceiling_ordinal = arity; return; }

				//全排列--------------------------------------------------------------------------------

				if (max_index == MaxPosition)
				{
					//此时 step_position 之后的 index 后缀是降序
					//并且 step_digit 的候选项就在其中，即大于当前 step_digit 的最小 digit
					//交换二者，step_position 之后的 index 后缀仍然保持降序

					std::size_t& step_digit{ index[step_position] };
					std::size_t swap_position{ MaxPosition };

					while (index[swap_position] < step_digit)
					{
						--swap_position;
					}

					std::size_t temp_digit{ step_digit };

					step_digit = index[swap_position];
					index[swap_position] = temp_digit;

					//将 step_position 之后的 index 后缀通过原地翻转，由降序改为升序

					std::size_t left_position{ step_position + 1 };
					std::size_t right_position{ MaxPosition };

					while (left_position < right_position)
					{
						temp_digit = index[left_position];
						index[left_position] = index[right_position];
						index[right_position] = temp_digit;
						++left_position;
						--right_position;
					}

					//更新 step_position

					const std::size_t max_steppable_position{ MaxPosition - 1 }; // arity >= 2

					if (step_position < max_steppable_position)
					{
						step_position = max_steppable_position;
						return;
					}

					while (step_position > 0)
					{
						--step_position;
						if (index[step_position] < index[step_position + 1]) { return; }
					}

					step_position = arity; //当前 index 无后继
					return;
				}

				//部分排列--------------------------------------------------------------------------------

				//需要更新 step_position 后续位
				if (step_position < MaxPosition)
				{
					//此时 step_position 之后的 index 后缀是降序
					//通过在 used_digit_sequence 中进行归并逆运算来移除这些后缀

					std::size_t position_cursor{ step_position + 1 };
					std::size_t ordinal_cursor{ MaxPosition };
					std::size_t should_remove_digit{ index[position_cursor] };

					for (std::size_t i{ MaxPosition }; i > 0;)
					{
						// step_position 之后的 index 后缀已被移除
						if (position_cursor == MaxPosition)
						{
							//直接消耗剩余的 i
							while (i > 0)
							{
								--i;
								--ordinal_cursor;
								used_digit_sequence[ordinal_cursor] = used_digit_sequence[i];
							}

							break;
						}
						
						--i;
						const std::size_t pending_digit{ used_digit_sequence[i] };

						if (pending_digit == should_remove_digit)
						{
							++position_cursor;
							should_remove_digit = index[position_cursor];
						}
						else
						{
							--ordinal_cursor;
							used_digit_sequence[ordinal_cursor] = pending_digit;
						}
					}

					//单独更新 step_digit 及其在 used_digit_sequence 的位置
					
					std::size_t& step_digit{ index[step_position] };
					std::size_t step_ordinal{ ordinal_cursor };
										
					while (used_digit_sequence[step_ordinal] != step_digit)
					{
						++step_ordinal;
					}

					++step_digit;
					++used_digit_sequence[step_ordinal];

					std::size_t step_digit_ceiling_ordinal{ step_ordinal + 1 };

					while (step_digit == used_digit_sequence[step_digit_ceiling_ordinal])
					{
						++step_digit;
						++used_digit_sequence[step_digit_ceiling_ordinal];
						++step_digit_ceiling_ordinal;
					}

					//更新后，step_position 之后的 index 后缀应为升序
					//通过在 used_digit_sequence 中线性扫描来添加这些后缀
					
					std::size_t try_append_digit{ 0 };
					std::size_t append_digit_ceiling{ used_digit_sequence[ordinal_cursor] };
					position_cursor = step_position + 1;

					while (position_cursor < MaxPosition)
					{
						used_digit_sequence[try_append_digit] = try_append_digit;

						if (try_append_digit == append_digit_ceiling)
						{
							++ordinal_cursor;
							append_digit_ceiling = used_digit_sequence[ordinal_cursor];
						}
						else
						{
							index[position_cursor] = try_append_digit;
							++position_cursor;
						}

						++try_append_digit;
					}

					// used_digit_sequence 已完成更新，只需更新 index_tail

					while (try_append_digit == used_digit_sequence[ordinal_cursor])
					{
						++try_append_digit;
						++ordinal_cursor;
					}

					index[MaxPosition] = try_append_digit;
					index_tail_ceiling_ordinal = ordinal_cursor;

					step_position = MaxPosition; //不能用于全排列
					return;
				}

				// step_position == MaxPosition，不需要更新 step_position 后续位

				std::size_t& index_tail{ index[MaxPosition] };
				++index_tail;

				//采用线性递增搜索，index_tail 的一轮完整 step 累积时间开销是 O(arity)
				//但如果改成二分查找当次有效 index_tail_ceiling_ordinal，该开销会变成 O(arity·log(arity))
				while (index_tail == used_digit_sequence[index_tail_ceiling_ordinal])
				{
					++index_tail;
					++index_tail_ceiling_ordinal;
				}

				// step_position 仍然是 MaxPosition
				if (index_tail + MaxPosition - index_tail_ceiling_ordinal < max_index) { return; }

				//不能继续在 MaxPosition 上 step，需要寻找新的 step_position

				while (step_position > 0)
				{
					--step_position;
					std::size_t step_digit{ index[step_position] };

					std::size_t greater_digit_count{ 0 };
					for (std::size_t i{ 0 }; i < step_position; ++i)
					{
						if (index[i] > step_digit) { ++greater_digit_count; }
					}

					if (step_digit + greater_digit_count < max_index) { return; }
				}

				step_position = arity; //当前 index 无后继
			}
		};

		struct reverse_index_traverser
		{
			const std::size_t max_index;
			std::size_t step_position{ arity }; // > MaxPosition 表示当前 index 无后继
			index_type index{};

			//从大到小排列
			//不存储 index_tail，改为末尾存哨兵 SIZE_MAX 用于 index_tail 的 step
			//仅用于部分排列
			index_type used_digit_sequence{};

			// index_tail 所在的连续区间上界在 used_digit_sequence 中的序号
			//数值仅用于部分排列
			// > MaxPosition 表示当前 index 无效
			std::size_t index_tail_floor_ordinal{ arity };

			reverse_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr reverse_index_traverser(extent_type extent) noexcept
				: max_index{ extent.i() - 1 }
			{
				const std::size_t extent_i{ extent.i() };

				if (extent_i < arity) { return; }

				index_tail_floor_ordinal = MaxPosition; //当前 index 有效，arity >= 1

				std::size_t digit{ extent_i - 1 };

				for (std::size_t i{ 0 }; i < arity; ++i)
				{
					index[i] = digit;
					--digit;
				}

				if (max_index == MaxPosition) //全排列
				{
					step_position = MaxPosition - 1; // arity >= 2
				}
				else //部分排列
				{
					digit = extent_i - 1;

					for (std::size_t i{ 0 }; i < MaxPosition; ++i)
					{
						used_digit_sequence[i] = digit;
						--digit;
					}

					used_digit_sequence[MaxPosition] = std::numeric_limits<std::size_t>::max();
					step_position = MaxPosition; //若初始 index 有效，则总是有后继，arity >= 1
				}
			}

			constexpr bool done() const noexcept { return index_tail_floor_ordinal > MaxPosition; }

			constexpr const index_type& state() const noexcept
			{
				assert(!done() && "[logicwise] Accessing illegal index.");

				return index;
			}

			constexpr void step() noexcept
			{
				// step_position > MaxPosition 表示当前 index 无后继
				// index_tail_floor_ordinal > MaxPosition 表示当前 index 无效
				if (step_position > MaxPosition) { index_tail_floor_ordinal = arity; return; }

				//全排列--------------------------------------------------------------------------------

				if (max_index == MaxPosition)
				{
					//此时 step_position 之后的 index 后缀是升序
					//并且 step_digit 的候选项就在其中，即小于当前 step_digit 的最大 digit
					//交换二者，step_position 之后的 index 后缀仍然保持升序

					std::size_t& step_digit{ index[step_position] };
					std::size_t swap_position{ MaxPosition };

					while (index[swap_position] > step_digit)
					{
						--swap_position;
					}

					std::size_t temp_digit{ step_digit };

					step_digit = index[swap_position];
					index[swap_position] = temp_digit;

					//将 step_position 之后的 index 后缀通过原地翻转，由升序改为降序

					std::size_t left_position{ step_position + 1 };
					std::size_t right_position{ MaxPosition };

					while (left_position < right_position)
					{
						temp_digit = index[left_position];
						index[left_position] = index[right_position];
						index[right_position] = temp_digit;
						++left_position;
						--right_position;
					}

					//更新 step_position

					const std::size_t max_steppable_position{ MaxPosition - 1 }; // arity >= 2

					if (step_position < max_steppable_position)
					{
						step_position = max_steppable_position;
						return;
					}

					while (step_position > 0)
					{
						--step_position;

						if (index[step_position] > index[step_position + 1]) { return; }
					}

					step_position = arity; //当前 index 无后继
					return;
				}

				//部分排列--------------------------------------------------------------------------------

				//需要更新 step_position 后续位
				if (step_position < MaxPosition)
				{
					//此时 step_position 之后的 index 后缀是升序
					//通过在 used_digit_sequence 中进行归并逆运算来移除这些后缀

					std::size_t position_cursor{ step_position + 1 };
					std::size_t ordinal_cursor{ MaxPosition };
					std::size_t should_remove_digit{ index[position_cursor] };

					for (std::size_t i{ MaxPosition }; i > 0;)
					{
						// step_position 之后的 index 后缀已被移除
						if (position_cursor == MaxPosition)
						{
							//直接消耗剩余的 i
							while (i > 0)
							{
								--i;
								--ordinal_cursor;
								used_digit_sequence[ordinal_cursor] = used_digit_sequence[i];
							}

							break;
						}

						--i;
						const std::size_t pending_digit{ used_digit_sequence[i] };

						if (pending_digit == should_remove_digit)
						{
							++position_cursor;
							should_remove_digit = index[position_cursor];
						}
						else
						{
							--ordinal_cursor;
							used_digit_sequence[ordinal_cursor] = pending_digit;
						}
					}

					//单独更新 step_digit 及其在 used_digit_sequence 的位置

					std::size_t& step_digit{ index[step_position] };
					std::size_t step_ordinal{ ordinal_cursor };

					while (used_digit_sequence[step_ordinal] != step_digit)
					{
						++step_ordinal;
					}

					--step_digit;
					--used_digit_sequence[step_ordinal];

					std::size_t step_digit_floor_ordinal{ step_ordinal + 1 };

					while (step_digit == used_digit_sequence[step_digit_floor_ordinal])
					{
						--step_digit;
						--used_digit_sequence[step_digit_floor_ordinal];
						++step_digit_floor_ordinal;
					}

					//更新后，step_position 之后的 index 后缀应为降序
					//通过在 used_digit_sequence 中线性扫描来添加这些后缀

					std::size_t try_append_digit{ max_index };
					std::size_t append_digit_floor{ used_digit_sequence[ordinal_cursor] };
					position_cursor = step_position + 1;

					for (std::size_t i{ 0 }; position_cursor < MaxPosition; ++i)
					{
						used_digit_sequence[i] = try_append_digit;

						//此处用 == 而非 >，确保当 ordinal_cursor 触及末尾哨兵 SIZE_MAX 时正确进入 else 分支
						if (try_append_digit == append_digit_floor)
						{
							++ordinal_cursor;
							append_digit_floor = used_digit_sequence[ordinal_cursor];
						}
						else
						{
							index[position_cursor] = try_append_digit;
							++position_cursor;
						}

						--try_append_digit;
					}

					// used_digit_sequence 已完成更新，只需更新 index_tail

					while (try_append_digit == used_digit_sequence[ordinal_cursor])
					{
						--try_append_digit;
						++ordinal_cursor;
					}

					index[MaxPosition] = try_append_digit;
					index_tail_floor_ordinal = ordinal_cursor;

					step_position = MaxPosition; //不能用于全排列
					return;
				}

				// step_position == MaxPosition，不需要更新 step_position 后续位

				std::size_t& index_tail{ index[MaxPosition] };
				--index_tail;

				//采用线性递减搜索，index_tail 的一轮完整 step 累积时间开销是 O(arity)
				//但如果改成二分查找当次有效 index_tail_ceiling_ordinal，该开销会变成 O(arity·log(arity))
				while (index_tail == used_digit_sequence[index_tail_floor_ordinal])
				{
					--index_tail;
					++index_tail_floor_ordinal;
				}

				// step_position 仍然维持 MaxPosition
				if (index_tail > MaxPosition - index_tail_floor_ordinal) { return; }

				//不能继续在 MaxPosition 上 step，需要寻找新的 step_position

				while (step_position > 0)
				{
					--step_position;
					std::size_t step_digit{ index[step_position] };

					std::size_t less_digit_count{ 0 };
					for (std::size_t i{ 0 }; i < step_position; ++i)
					{
						if (index[i] < step_digit) { ++less_digit_count; }
					}

					if (step_digit > less_digit_count) { return; }
				}

				step_position = arity; //当前 index 无后继
			}
		};

		using fast_index_traverser = forward_index_traverser;
		using light_index_traverser = forward_index_traverser;

	};

	template<> struct permutation_multiplet_impl<0> { using type = multipletwise_null<0>; };
	template<> struct permutation_multiplet_impl<1> { using type = multipletwise_element; };
	template<> struct permutation_multiplet_impl<2> { using type = multipletwise_permutation_pair; };

	template<std::integral auto Arity> requires (Arity >= 0)
	using permutation_multiplet =
		typename permutation_multiplet_impl<static_cast<std::size_t>(Arity)>::type;

}
