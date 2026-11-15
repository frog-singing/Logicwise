// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/arrangement/type.h>
#include <logicwise/index/type.h>
#include <logicwise/semantics/guard/safe_integer_cast.h>
#include <logicwise/arrangement/nullwise/null.h>
#include <logicwise/arrangement/elementwise/element.h>
#include <logicwise/arrangement/bipartite/cartesian_product_pair.h>
#include <cstddef> //用于 std::size_t
#include <cassert> //用于 assert
#include <array> //用于 std::array


namespace logicwise::detail
{
	template<std::size_t Arity>
	struct cartesian_product_tuple_impl;

	struct cartesian_product_tuple;
}


//逻辑维度::细节
namespace logicwise::detail
{
	//排布::多部 arrangement::multipartite================================================================================

	//笛卡尔积多元组
	//主模板中 Arity 至少为 1
	template<std::size_t Arity>
	struct cartesian_product_tuple_impl : multipartite_arrangement_tag
	{
		using type = cartesian_product_tuple_impl;

		static constexpr std::size_t arity{ Arity };

		using extent_type = Extent<arity>;
		using index_trait = IndexTrait<arity>;
		using index_type = typename index_trait::index_type;

		static constexpr std::size_t MaxPosition{ arity - 1 }; //arity >= 1

		static constexpr std::size_t index_count(const extent_type& extent) noexcept
		{
			return extent.volume();
		}

		static constexpr auto unrank(const extent_type& extent, std::size_t scalar_index) noexcept
		{
			assert(scalar_index < index_count(extent) && "[logicwise] Scalar index out of range.");

			index_type index{};
			std::size_t remaining_index_count{ scalar_index };
			std::size_t position{ arity };

			for (std::size_t i{ 0 }; i < arity; ++i)
			{
				--position;
				std::size_t extent_current{ extent[position] };
				index[position] = remaining_index_count % extent_current;
				remaining_index_count /= extent_current;
			}

			return index;
		}

		static constexpr bool valid_index(const extent_type& extent, const index_type& index) noexcept
		{
			for (std::size_t i{ 0 }; i < arity; ++i)
			{
				if (index[i] >= extent[i]) { return false; }
			}

			return true;
		}

		struct forward_index_traverser
		{
			index_type index_closed_bound{}; //const
			std::size_t max_steppable_position{ arity }; //arity >= 1
			std::size_t position{ arity };
			index_type index{};

			forward_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr forward_index_traverser(const extent_type& extent) noexcept
			{
				for (std::size_t i{ 0 }; i < arity; ++i)
				{
					if (extent[i] == 0) { return; }

					index_closed_bound[i] = extent[i] - 1;
				}

				max_steppable_position = 0; //当前 index 有效

				for (std::size_t i{ 0 }; i < arity; ++i)
				{
					--position;

					if(extent[position] > 1)
					{
						max_steppable_position = position;
						return;
					}
				}

				position = arity; //当前 index 无后继
			}

			constexpr bool done() const noexcept { return max_steppable_position > MaxPosition; }

			constexpr const index_type& state() const noexcept
			{
				assert(!done() && "[logicwise] Accessing illegal index.");

				return index;
			}

			constexpr void step() noexcept
			{
				//position > MaxPosition 表示当前 index 无后继
				//max_steppable_position > MaxPosition 表示当前 index 无效
				if (position > MaxPosition) { max_steppable_position = arity; return; }

				std::size_t& index_current{ index[position] };
				++index_current;

				if (position < max_steppable_position)
				{
					for (std::size_t i{ position + 1 }; i <= max_steppable_position; ++i)
					{
						index[i] = 0;
					}

					position = max_steppable_position;
					return;
				}

				if (index_current < index_closed_bound[position]) { return; }

				for (std::size_t i{ 0 }; i < max_steppable_position; ++i)
				{
					--position;

					if (index[position] < index_closed_bound[position]) { return; }
				}

				position = arity;
			}
		};

		struct reverse_index_traverser
		{
			index_type index_closed_bound{}; //const
			std::size_t max_steppable_position{ arity }; //arity >= 1
			std::size_t position{ arity };
			index_type index{};

			reverse_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr reverse_index_traverser(const extent_type& extent) noexcept
			{
				for (std::size_t i{ 0 }; i < arity; ++i)
				{
					if (extent[i] == 0) { return; }

					std::size_t bound_current{ extent[i] - 1 };
					index_closed_bound[i] = bound_current;
					index[i] = bound_current;
				}

				max_steppable_position = 0; //当前 index 有效

				for (std::size_t i{ 0 }; i < arity; ++i)
				{
					--position;

					if (extent[position] > 1)
					{
						max_steppable_position = position;
						return;
					}
				}

				position = arity; //当前 index 无后继
			}

			constexpr bool done() const noexcept { return max_steppable_position > MaxPosition; }

			constexpr const index_type& state() const noexcept
			{
				assert(!done() && "[logicwise] Accessing illegal index.");

				return index;
			}

			constexpr void step() noexcept
			{
				//position > MaxPosition 表示当前 index 无后继
				//max_steppable_position > MaxPosition 表示当前 index 无效
				if (position > MaxPosition) { max_steppable_position = arity; return; }

				std::size_t& index_current{ index[position] };
				--index_current;

				if (position < max_steppable_position)
				{
					for (std::size_t i{ position + 1 }; i <= max_steppable_position; ++i)
					{
						index[i] = index_closed_bound[i];
					}

					position = max_steppable_position;
					return;
				}

				if (index_current > 0) { return; }

				for (std::size_t i{ 0 }; i < max_steppable_position; ++i)
				{
					--position;

					if (index[position] > 0) { return; }
				}

				position = arity;
			}
		};

		using fast_index_traverser = forward_index_traverser;
		using light_index_traverser = forward_index_traverser;

	};

	template<> struct cartesian_product_tuple_impl<0> { using type = multipartite_null; };
	template<> struct cartesian_product_tuple_impl<1> { using type = multipartite_element; };
	template<> struct cartesian_product_tuple_impl<2> { using type = multipartite_cartesian_product_pair; };

	struct cartesian_product_tuple : multipartite_arrangement_tag
	{
		template<std::size_t Arity>
		using arrangement = cartesian_product_tuple_impl<Arity>::type;
	};

}
