// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/arrangement/type.h>
#include <logicwise/index/type.h>
#include <logicwise/semantics/guard/safe_integer_cast.h>
#include <concepts> //用于 std::same_as，C++20标准
#include <cstddef> //用于 std::size_t
#include <cassert> //用于 assert
#include <exception> //用于 std::terminate


//逻辑导向::细节
namespace logicwise::detail
{
	//排布::视图排布 arrangement::view arrangement================================================================================

	//基础视图排布
	template<typename Component, auto Data>
	struct base_view_arrangement
	{
		using index_type = typename Component::index_trait::index_type;
		using index_integer_type = int;

		static_assert(std::same_as<typename decltype(Data)::index_type, index_type>,
			"[logicwise] Incompatible index type of view data.");

		static constexpr std::size_t DataSize{ Data.size };

		template<typename Component::extent_type Extent>
		static constexpr bool ValidExtent = [] {
			static_assert(Component::valid_extent(Extent), "[logicwise] Invalid extent.");
			return true;
		}();

		static constexpr void verify_extent(typename Component::extent_type const& extent) noexcept
		{
			if (!Component::valid_extent(extent)) [[unlikely]]
			{
				assert(false && "[logicwise] Invalid extent.");
				std::terminate();
			}
		}

		static constexpr std::size_t index_count(typename Component::extent_type const& extent) noexcept
		{
			verify_extent(extent);
			return DataSize;
		}

		static constexpr auto unrank(typename Component::extent_type const& extent,
			std::size_t scalar_index) noexcept
		{
			assert(scalar_index < index_count(extent) && "[logicwise] Scalar index out of range.");

			return Data[scalar_index];
		}

		static constexpr bool valid_index(typename Component::extent_type const& extent,
			const index_type& index) noexcept
		{
			assert(Component::valid_extent(extent) && "[logicwise] Invalid extent.");

			for (std::size_t i{ 0 }; i < DataSize; ++i)
			{
				if (Data[i] == index) { return true; }
			}

			return false;
		}

		//存在重复索引，不提供 rank 方法

		struct forward_index_traverser
		{
			std::size_t scalar_index{ 0 };

			forward_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr forward_index_traverser(typename Component::extent_type const& extent) noexcept
			{
				verify_extent(extent);
			}

			constexpr bool done() const noexcept { return scalar_index >= DataSize; }

			constexpr auto state() const noexcept
			{
				assert(!done() && "[logicwise] Accessing illegal index.");

				return Data[scalar_index];
			}

			constexpr void step() noexcept { ++scalar_index; }
		};

		struct reverse_index_traverser
		{
			index_integer_type scalar_index;

			reverse_index_traverser() = delete; //禁用默认构造函数

			explicit constexpr reverse_index_traverser(typename Component::extent_type const& extent) noexcept
				: scalar_index{ safe_integer_cast<index_integer_type>(index_count(extent)) - 1 }
			{}

			constexpr bool done() const noexcept { return scalar_index < 0; }

			constexpr auto state() const noexcept
			{
				assert(!done() && "[logicwise] Accessing illegal index.");

				return Data[static_cast<std::size_t>(scalar_index)];
			}

			constexpr void step() noexcept { --scalar_index; }
		};

		using fast_index_traverser = forward_index_traverser;
		using light_index_traverser = forward_index_traverser;

	};

	//逐元素视图排布
	template<Extent1D ContextExtent>
	struct elementwise_view_arrangement
	{
		struct component
		{
			using extent_type = Extent1D;
			using index_trait = IndexTraitScalar;

			static constexpr bool valid_extent(extent_type extent) noexcept
			{
				return extent.i() >= ContextExtent.i();
			}
		};

		template<auto Data>
		struct with_data
			: component
			, base_view_arrangement<component, Data>
			, elementwise_arrangement_tag
		{};

	};

	//逐多元组视图排布
	template<Extent1D ContextExtent>
	struct multipletwise_view_arrangement
	{
		template<auto Data>
		struct component
		{
			// index_type 为 std::array<std::size_t, Dimension>
			static constexpr std::size_t arity
			{
				IndexTypeTrait<typename decltype(Data)::index_type>::index_extent.i()
			};

			using extent_type = Extent1D;
			using index_trait = IndexTrait<arity>;

			static constexpr bool valid_extent(extent_type extent) noexcept
			{
				return extent.i() >= ContextExtent.i();
			}
		};

		template<auto Data>
		struct with_data
			: component<Data>
			, base_view_arrangement<component<Data>, Data>
			, multipletwise_arrangement_tag
		{};

	};

	//二部视图排布
	template<Extent2D ContextExtent>
	struct bipartite_view_arrangement
	{
		struct component
		{
			static constexpr std::size_t arity{ 2 };

			using extent_type = Extent2D;
			using index_trait = IndexTrait2D;

			static constexpr bool valid_extent(extent_type extent) noexcept
			{
				return extent.i() >= ContextExtent.i() && extent.j() >= ContextExtent.j();
			}
		};

		template<auto Data>
		struct with_data
			: component
			, base_view_arrangement<component, Data>
			, bipartite_arrangement_tag
		{};

	};

	//带填充二部视图排布
	template<Extent2D ContextExtent>
	struct bipartite_view_arrangement_with_padding
	{
		struct component
		{
			static constexpr std::size_t arity{ 2 };

			using extent_type = Extent2D;
			using index_trait = IndexTraitPadding2D;

			static constexpr std::size_t ContextExtentI{ ContextExtent.i() };
			static constexpr std::size_t ContextExtentJ{ ContextExtent.j() };

			static constexpr bool valid_extent(extent_type extent) noexcept
			{
				if constexpr (ContextExtentI > ContextExtentJ)
				{
					return extent.i() >= ContextExtentI && extent.j() == ContextExtentJ;
				}
				else if constexpr (ContextExtentI < ContextExtentJ)
				{
					return extent.i() == ContextExtentI && extent.j() >= ContextExtentJ;
				}
				else // ContextExtentI == ContextExtentJ，两个维度均可扩张
				{
					return extent.i() >= ContextExtentI && extent.j() >= ContextExtentJ;
				}
			}
		};

		template<auto Data>
		struct with_data
			: component
			, base_view_arrangement<component, Data>
			, bipartite_arrangement_tag
			, arrangement_with_padding_tag
		{};

	};

	//多部视图排布
	template<auto ContextExtent>
	struct multipartite_view_arrangement
	{
		struct component
		{
			static constexpr std::size_t arity{ ContextExtent.dimension };

			using extent_type = decltype(ContextExtent);
			using index_trait = IndexTrait<arity>;

			static constexpr bool valid_extent(const extent_type& extent) noexcept
			{
				for (std::size_t i{ 0 }; i < arity; ++i)
				{
					if (extent[i] < ContextExtent[i]) { return false; }
				}

				return true;
			}
		};

		template<auto Data>
		struct with_data
			: multipartite_arrangement_tag
			, uninstantiated_arrangement_tag
		{
			template<std::size_t Arity>
			struct arrangement
				: component
				, base_view_arrangement<component, Data>
				, multipartite_arrangement_tag
			{
				static_assert(Arity == ContextExtent.dimension, "[logicwise] Arity and ContextExtent dimension mismatch.");
			};
		};

	};

	//带填充多部视图排布
	template<auto ContextExtent>
	struct multipartite_view_arrangement_with_padding
	{
		struct component
		{
			static constexpr std::size_t arity{ ContextExtent.dimension };

			using extent_type = decltype(ContextExtent);
			using index_trait = IndexTraitPadding<arity>;

			static constexpr std::size_t MaxContextExtent{ ContextExtent.max() };

			static constexpr bool valid_extent(const extent_type& extent) noexcept
			{
				for (std::size_t i{ 0 }; i < arity; ++i)
				{
					const std::size_t context_extent_current{ ContextExtent[i] };

					if (context_extent_current == MaxContextExtent)
					{
						if (extent[i] < MaxContextExtent) { return false; }
					}
					else
					{
						if (extent[i] != context_extent_current) { return false; }
					}
				}

				return true;
			}
		};

		template<auto Data>
		struct with_data
			: multipartite_arrangement_tag
			, uninstantiated_arrangement_tag
			, arrangement_with_padding_tag
		{
			template<std::size_t Arity>
			struct arrangement
				: component
				, base_view_arrangement<component, Data>
				, multipartite_arrangement_tag
				, arrangement_with_padding_tag
			{
				static_assert(Arity == ContextExtent.dimension, "[logicwise] Arity and ContextExtent dimension mismatch.");
			};
		};

	};

}
