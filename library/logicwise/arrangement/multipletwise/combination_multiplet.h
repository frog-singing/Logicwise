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
#include <logicwise/arrangement/pairwise/combination_pair.h>
#include <cstddef> //用于 std::size_t
#include <algorithm> //用于 std::min, std::max
#include <cassert> //用于 assert
#include <concepts> //用于 std::integral，C++20标准


//逻辑维度::细节
namespace logicwise::detail
{
	//排布::逐多元组 arrangement::multipletwise================================================================================

	//保序组合多元组
    //主模板中 Arity 至少为 2
	template<std::size_t Arity>
	struct combination_multiplet_impl : multipletwise_arrangement_tag
	{
		using type = combination_multiplet_impl;

        static constexpr std::size_t arity{ Arity };

		using extent_type = Extent1D;
		using index_trait = IndexTrait<arity>;
		using index_type = typename index_trait::index_type;
		using index_integer_type = int;

		static constexpr auto SampleSize{ safe_integer_cast<index_integer_type>(arity) };

        static constexpr std::size_t index_count(extent_type extent) noexcept
        {
			return combination(extent.i(), arity);
        }

        static constexpr auto unrank(extent_type extent, std::size_t scalar_index) noexcept
        {
			assert(scalar_index < index_count(extent) && "[logicwise] Scalar index out of range.");

            const std::size_t extent_i{ extent.i() };

            index_type index{};
            std::size_t low{ 0 };
            std::size_t reverse_index_count{ combination(extent_i, arity) - scalar_index };

            for (std::size_t i{ 0 }; i < arity; ++i)
            {
				const std::size_t current_sample_size{ arity - i }; //arity > i

                //index_current 属于左闭右开区间 [low, high)
                std::size_t index_current{};
                std::size_t high{ extent_i - current_sample_size + 1 };

                while (low < high)
				{
					std::size_t middle{ low + (high - low) / 2 };
                    std::size_t max_reverse_index_count{ combination(extent_i - middle, current_sample_size) };

                    if (max_reverse_index_count < reverse_index_count)
					{
						high = middle;
					}
					else
					{
						index_current = middle;

                        if (max_reverse_index_count == reverse_index_count)
                        {
                            //已命中 index，直接消耗剩余的 i
                            while (i < arity)
                            {
                                index[i] = index_current;
                                ++i;
                                ++index_current;
                            }

                            return index;
                        }

						low = middle + 1;
					}
				}

				index[i] = index_current;
				low = index_current + 1;
                reverse_index_count -= combination(extent_i - index_current - 1, current_sample_size);
            }

			return index;
        }

        static constexpr bool valid_index(extent_type extent, const index_type& index) noexcept
        {
			std::size_t index_current{ index[0] };

            for (std::size_t i{ 1 }; i < arity; ++i)
			{
                std::size_t index_next{ index[i] };

                if (index_current >= index_next) { return false; }

                index_current = index_next;
			}

			if (index_current >= extent.i()) { return false; }

            return true;
        }

		struct forward_index_traverser
        {
            const index_integer_type max_index;
            index_integer_type index_tail;
            index_type index{};

            forward_index_traverser() = delete; //禁用默认构造函数

            explicit constexpr forward_index_traverser(extent_type extent) noexcept
                : max_index{ safe_integer_cast<index_integer_type>(extent.i()) - 1 }
                , index_tail{ SampleSize - 1 }
            {
                //if constexpr (arity == 0) { index_tail = max_index + 1; return; }
				//index_tail = SampleSize - 1;

                for (std::size_t i{ 0 }; i < arity; ++i)
                {
                    index[i] = i;
                }
            }

            constexpr bool done() const noexcept { return index_tail > max_index; }

            constexpr const index_type& state() const noexcept
            {
                assert(!done() && index_tail >= 0 && "[logicwise] Accessing illegal index.");
                
                return index;
            }

			constexpr void step() noexcept //requires (arity >= 2)
            {
				//不要用 index_tail < max_index，否则处于非法索引时 step 会导致非法状态不能被 if 快速捕获，导致无效开销
				if (index_tail != max_index)
				{
					++index_tail;
					++index[arity - 1];
					return;
				}

                std::size_t position{ arity - 2 };

                while (position > 0 && index[position] + 1 == index[position + 1])
                {
                    --position;
                }

                std::size_t index_current{ index[position] };

                for (std::size_t i{ position }; i < arity; ++i)
                {
                    ++index_current;
					index[i] = index_current;
                }

                //index_current 最大为 max_index + 1，该值最大为 std::numeric_limits<index_integer_type>::max()
                //不会导致 static_cast 溢出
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
                : max_index{ extent.i() - 1 }
                , index_head{ safe_integer_cast<index_integer_type>(extent.i()) - SampleSize }
            {
                //if constexpr (arity == 0) { index_head = -1; return; }
                //index_head = safe_integer_cast<index_integer_type>(extent.i()) - SampleSize;

                std::size_t index_current{ static_cast<std::size_t>(index_head) };

                for (std::size_t i{ 0 }; i < arity; ++i)
                {
                    index[i] = index_current;
                    ++index_current;
                }
            }

            constexpr bool done() const noexcept { return index_head < 0; }

            constexpr const index_type& state() const noexcept
            {
                assert(!done() && "[logicwise] Accessing illegal index.");

                return index;
            }

            constexpr void step() noexcept //requires (arity >= 1)
            {
                std::size_t position{ arity - 1 };

                while (position > 0 && index[position - 1] == index[position] - 1)
                {
                    --position;
                }

                if (position == 0) { --index_head; }

                --index[position];

                std::size_t index_current{ max_index };

                for (std::size_t i{ arity - 1 }; i > position; --i)
                {
                    index[i] = index_current;
					--index_current;
                }
            }
        };

        using fast_index_traverser = forward_index_traverser;
        using light_index_traverser = forward_index_traverser;

	};
	
	template<> struct combination_multiplet_impl<0> { using type = multipletwise_null<0>; };
	template<> struct combination_multiplet_impl<1> { using type = multipletwise_element; };
	template<> struct combination_multiplet_impl<2> { using type = combination_pair; };

	template<std::integral auto Arity> requires (Arity >= 0)
	using combination_multiplet =
        typename combination_multiplet_impl<static_cast<std::size_t>(Arity)>::type;

}
