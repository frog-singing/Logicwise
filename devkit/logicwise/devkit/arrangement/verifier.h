// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include "constraint.h"
#include <cstddef> //用于 std::size_t
#include <algorithm> //用于 std::ranges::equal, std::ranges::sort
#include <array> //用于 std::array
#include <vector> //用于 std::vector (C++20 constexpr 动态序列)


//排布 arrangement================================================================================

//逻辑导向::开发套件::细节
namespace logicwise::devkit::detail
{
	//辅助：收集遍历器的输出序列
	template<typename TraverserType, typename IndexType, typename ExtentType>
	[[nodiscard]] constexpr std::vector<IndexType> collect_index_sequence(ExtentType extent)
	{
		std::vector<IndexType> sequence{};

		for (TraverserType traverser{ extent }; !traverser.done(); traverser.step())
		{
			sequence.push_back(traverser.state());
		}

		return sequence;
	}

	//微检查器 1：内蕴代数一致性（4 路遍历器序列一致性 + index_count 数量校验 + rank / unrank 序列一致性）
	template<BasicArrangement Arrangement>
	[[nodiscard]] constexpr bool verify_arrangement_intrinsic_consistency(typename Arrangement::extent_type extent)
	{
		using index_type = typename Arrangement::index_type;

		const std::size_t expected_count{ Arrangement::index_count(extent) };

		// 1. 收集正向、逆向、快速、轻量 4 路遍历器结果
		const auto forward_sequence = collect_index_sequence<
			typename Arrangement::forward_index_traverser, index_type>(extent);

		const auto reverse_sequence = collect_index_sequence<
			typename Arrangement::reverse_index_traverser, index_type>(extent);

		const auto fast_sequence = collect_index_sequence<
			typename Arrangement::fast_index_traverser, index_type>(extent);

		const auto light_sequence = collect_index_sequence<
			typename Arrangement::light_index_traverser, index_type>(extent);

		// 2. 校验四路遍历器输出总数均等于 index_count
		if (
			forward_sequence.size()	!= expected_count ||
			reverse_sequence.size()	!= expected_count ||
			fast_sequence.size()	!= expected_count ||
			light_sequence.size()	!= expected_count
		)
		{
			return false;
		}

		// 3. 若配备了 rank，校验 rank 与 forward_sequence 匹配
		//如果排布的索引序列出现重复索引，则无 rank
		if constexpr (ArrangementWithRanker<Arrangement>)
		{
			for (std::size_t rank{ 0 }; rank < expected_count; ++rank)
			{
				if (Arrangement::rank(extent, forward_sequence[rank]) != rank)
				{
					return false;
				}
			}
		}

		// 4. 若配备了 unrank，校验 unrank 与 forward_sequence 匹配
		//如果排布无合法索引，则无 unrank
		if constexpr (ArrangementWithUnranker<Arrangement>)
		{
			for (std::size_t rank{ 0 }; rank < expected_count; ++rank)
			{
				if (Arrangement::unrank(extent, rank) != forward_sequence[rank])
				{
					return false;
				}
			}
		}

		// 5. 校验 forward 与 reverse 互为逆序
		for (std::size_t rank{ 0 }; rank < expected_count; ++rank)
		{
			if (forward_sequence[rank] != reverse_sequence[expected_count - 1 - rank])
			{
				return false;
			}
		}

		// 6. 校验 fast 与 light 排序后的多重集与 forward 全等
		auto forward_multiset{ forward_sequence };
		auto fast_multiset{ fast_sequence };
		auto light_multiset{ light_sequence };

		std::ranges::sort(forward_multiset);
		std::ranges::sort(fast_multiset);
		std::ranges::sort(light_multiset);

		return std::ranges::equal(forward_multiset, fast_multiset) &&
			std::ranges::equal(forward_multiset, light_multiset);
	}

	//--------------------------------------------------------------------------------

	//辅助：判定 forward_sequence 与 lexicographical_set 是否匹配
	template<typename IndexType>
	[[nodiscard]] constexpr bool is_forward_sequence_matching_lexicographical_set(
		const std::vector<IndexType>& forward_sequence,
		const std::vector<IndexType>& lexicographical_set
	)
	{
		std::size_t sequence_size{ forward_sequence.size() }, lexicographical_size{ lexicographical_set.size() };

		if (sequence_size < lexicographical_size) { return false; }

		//若 forward_sequence 中无重复索引，则需要满足字典序
		if (sequence_size == lexicographical_size) { return forward_sequence == lexicographical_set; }

		//若 forward_sequence 中存在重复索引，则需要 lexicographical_set 是代表元集合
		auto forward_multiset{ forward_sequence };
		std::ranges::sort(forward_multiset);

		std::size_t cursor{ 0 }, i{ 0 };

		while (cursor < sequence_size && i < lexicographical_size)
		{
			const auto current_index{ forward_multiset[cursor] };

			while (cursor + 1 < sequence_size && forward_multiset[cursor + 1] == current_index)
			{
				++cursor;
			}

			if (current_index != lexicographical_set[i])
			{
				return false;
			}

			++cursor;
			++i;
		}

		return cursor == sequence_size && i == lexicographical_size;
	}

	//微检查器 2.1：标量索引（一维 extent）的线性网格 valid_index 真值集与序列匹配
	template<CompleteConcreteElementwiseArrangement Arrangement>
	[[nodiscard]] constexpr bool verify_concrete_elementwise_grid(typename Arrangement::extent_type extent)
	{
		using index_type = typename Arrangement::index_type;

		const auto forward_sequence = collect_index_sequence<
			typename Arrangement::forward_index_traverser,
			index_type
		>(extent);
		
		std::vector<index_type> lexicographical_set{}; //字典序索引集合

		for (std::size_t i{ 0 }; i < extent.i(); ++i)
		{
			if (Arrangement::valid_index(extent, i))
			{
				lexicographical_set.push_back(i);
			}
		}

		return is_forward_sequence_matching_lexicographical_set(forward_sequence, lexicographical_set);
	}

	//微检查器 2.2：同质单域（一维 extent）的笛卡尔幂网格 valid_index 真值集与序列匹配
	template<CompleteConcreteMultipletwiseArrangement Arrangement>
	[[nodiscard]] constexpr bool verify_concrete_multipletwise_grid(typename Arrangement::extent_type extent)
	{
		using index_type = typename Arrangement::index_type;
		constexpr std::size_t arity{ Arrangement::arity };

		const auto forward_sequence = collect_index_sequence<
			typename Arrangement::forward_index_traverser,
			index_type
		>(extent);
		
		std::vector<index_type> lexicographical_set{}; //字典序索引集合
		index_type current_index{};
		const std::size_t base{ extent.i() };

		// base 进制 arity 位数的全部有效索引收集
		while (true)
		{
			if (Arrangement::valid_index(extent, current_index))
			{
				lexicographical_set.push_back(current_index);
			}

			bool overflowing{ true };

			for (std::size_t position{ arity }; position > 0; )
			{
				--position;

				auto& current_digit{ current_index[position] };
				++current_digit;

				if (current_digit < base) { overflowing = false; break; }

				current_digit = 0;
			}

			if (overflowing) { break; }
		}

		return is_forward_sequence_matching_lexicographical_set(forward_sequence, lexicographical_set);
	}

	//微检查器 2.3：异质多部（多维 extent）的笛卡尔积网格 valid_index 真值集与序列匹配
	template<CompleteConcreteMultipartiteArrangement Arrangement>
	[[nodiscard]] constexpr bool verify_concrete_multipartite_grid(typename Arrangement::extent_type extent)
	{
		using index_type = typename Arrangement::index_type;
		constexpr std::size_t arity{ Arrangement::arity };

		const auto forward_sequence = collect_index_sequence<
			typename Arrangement::forward_index_traverser,
			index_type
		>(extent);

		std::vector<index_type> lexicographical_set{}; //字典序索引集合
		index_type current_index{};

		//变进制（第 position 位进制为 extent[position]）arity 位数的全部有效索引收集
		while (true)
		{
			if (Arrangement::valid_index(extent, current_index))
			{
				lexicographical_set.push_back(current_index);
			}

			bool overflowing{ true };

			for (std::size_t position{ arity }; position > 0; )
			{
				--position;

				auto& current_digit{ current_index[position] };
				++current_digit;

				if (current_digit < extent[position]) { overflowing = false; break; }

				current_digit = 0;
			}

			if (overflowing) { break; }
		}

		return is_forward_sequence_matching_lexicographical_set(forward_sequence, lexicographical_set);
	}

	//--------------------------------------------------------------------------------

	//验证完备实体逐元素排布
	template<CompleteConcreteElementwiseArrangement Arrangement>
	[[nodiscard]] constexpr bool verify_concrete_elementwise_arrangement(typename Arrangement::extent_type extent)
	{
		if constexpr (ArrangementWithExtentValidator<Arrangement>)
		{
			if (!Arrangement::valid_extent(extent)) { return true; }
		}

		return verify_arrangement_intrinsic_consistency<Arrangement>(extent) &&
			verify_concrete_elementwise_grid<Arrangement>(extent);
	}

	//验证完备实体逐多元组排布
	template<CompleteConcreteMultipletwiseArrangement Arrangement>
	[[nodiscard]] constexpr bool verify_concrete_multipletwise_arrangement(typename Arrangement::extent_type extent)
	{
		if constexpr (ArrangementWithExtentValidator<Arrangement>)
		{
			if (!Arrangement::valid_extent(extent)) { return true; }
		}

		return verify_arrangement_intrinsic_consistency<Arrangement>(extent) &&
			verify_concrete_multipletwise_grid<Arrangement>(extent);
	}

	//验证完备实体多部排布
	template<CompleteConcreteMultipartiteArrangement Arrangement>
	[[nodiscard]] constexpr bool verify_concrete_multipartite_arrangement(typename Arrangement::extent_type extent)
	{
		if constexpr (ArrangementWithExtentValidator<Arrangement>)
		{
			if (!Arrangement::valid_extent(extent)) { return true; }
		}

		return verify_arrangement_intrinsic_consistency<Arrangement>(extent) &&
			verify_concrete_multipartite_grid<Arrangement>(extent);
	}

	//验证完备虚拟多部排布
	template<CompleteVirtualMultipartiteArrangement Arrangement>
	[[nodiscard]] constexpr bool verify_virtual_multipartite_arrangement(typename Arrangement::extent_type extent)
	{
		if constexpr (ArrangementWithExtentValidator<Arrangement>)
		{
			if (!Arrangement::valid_extent(extent)) { return true; }
		}

		return verify_arrangement_intrinsic_consistency<Arrangement>(extent);
	}

}


//逻辑导向::开发套件::排布
namespace logicwise::devkit::arrangement
{
	using detail::verify_concrete_elementwise_arrangement;
	using detail::verify_concrete_multipletwise_arrangement;
	using detail::verify_concrete_multipartite_arrangement;
	using detail::verify_virtual_multipartite_arrangement;

}
