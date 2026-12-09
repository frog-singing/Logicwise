// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <cstddef> //用于 std::size_t
#include <utility> //用于 std::forward
#include <array> //用于 std::array
#include <algorithm> //用于 std::min, std::max
#include <iterator> //用于 std::reverse_iterator


namespace logicwise::detail
{
	template<typename IndexType>
	struct IndexProtocol;

	struct IndexTraitScalar;

	template<std::size_t Dimension>
	struct IndexTrait;

	template<std::size_t Dimension>
	struct IndexTraitPadding;

	template<std::size_t Dimension>
	struct Extent;

	template<typename IndexType, std::size_t MaxSize>
	struct ViewData;
}


//逻辑导向::细节
namespace logicwise::detail
{
	//索引 index================================================================================

	//索引协议
	template<typename IndexType>
	struct IndexProtocol
	{
		using index_type = IndexType;

		template<index_type... Index>
		struct index_sequence
		{
			template<template<index_type...> typename Wrapper>
			using apply = Wrapper<Index...>;

			template<typename Invocable>
			static constexpr decltype(auto) invoke(Invocable&& invocable)
			{
				return std::forward<Invocable>(invocable).template operator() < Index... > ();
			}
		};

	};

	//标量索引特征
	struct IndexTraitScalar : IndexProtocol<
		std::size_t // index_type
	>{};

	//索引特征
	using IndexTrait0D = IndexTrait<0>;
	using IndexTrait1D = IndexTrait<1>;
	using IndexTrait2D = IndexTrait<2>;
	//using IndexTrait3D = IndexTrait<3>;

	template<std::size_t Dimension>
	struct IndexTrait : IndexProtocol<
		std::array<std::size_t, Dimension> // index_type
	>{ static constexpr std::size_t dimension{ Dimension }; };

	//带填充索引特征
	using IndexTraitPadding0D = IndexTraitPadding<0>;
	using IndexTraitPadding1D = IndexTraitPadding<1>;
	using IndexTraitPadding2D = IndexTraitPadding<2>;

	template<std::size_t Dimension>
	struct [[nodiscard]] IndexPadding
	{
		static constexpr std::size_t dimension{ Dimension };

		std::array<std::size_t, dimension> component{}; //分量
		std::array<bool, dimension> should_pad{}; // true 表示填充

		[[nodiscard]] auto operator<=>(const IndexPadding&) const = default;
		[[nodiscard]] constexpr std::size_t operator[](std::size_t i) const noexcept { return component[i]; }
	};

	template<std::size_t Dimension>
	struct IndexTraitPadding : IndexProtocol<
		IndexPadding<Dimension> // index_type
	>{ static constexpr std::size_t dimension{ Dimension }; };

	//规模
	using Extent0D = Extent<0>;
	using Extent1D = Extent<1>;
	using Extent2D = Extent<2>;

	template<std::size_t Dimension>
	struct [[nodiscard]] Extent
	{
		static constexpr std::size_t dimension{ Dimension };

		std::array<std::size_t, dimension> component{}; //分量


		[[nodiscard]] constexpr std::size_t& i() noexcept requires (dimension >= 1) { return component[0]; }
		[[nodiscard]] constexpr std::size_t i() const noexcept requires (dimension >= 1) { return component[0]; }

		[[nodiscard]] constexpr std::size_t& j() noexcept requires (dimension >= 2) { return component[1]; }
		[[nodiscard]] constexpr std::size_t j() const noexcept requires (dimension >= 2) { return component[1]; }

		//[[nodiscard]] constexpr std::size_t& k() noexcept requires (dimension >= 3) { return component[2]; }
		//[[nodiscard]] constexpr std::size_t k() const noexcept requires (dimension >= 3) { return component[2]; }


		[[nodiscard]] bool operator==(const Extent&) const = default;
		[[nodiscard]] constexpr std::size_t operator[](std::size_t i) const noexcept { return component[i]; }
		
		[[nodiscard]] constexpr std::size_t volume() const noexcept
		{
			std::size_t volume{ 1 };
			for (auto value : component) { volume *= value; }
			return volume;
		}

		[[nodiscard]] constexpr std::size_t min() const noexcept requires (dimension >= 1) 
		{
			std::size_t min_component{ component[0] };

			for (std::size_t i{ 1 }; i < dimension; ++i)
			{
				min_component = (std::min)(min_component, component[i]);
			}

			return min_component;
		}

		[[nodiscard]] constexpr std::size_t max() const noexcept requires (dimension >= 1) 
		{
			std::size_t max_component{ component[0] };

			for (std::size_t i{ 1 }; i < dimension; ++i)
			{
				max_component = (std::max)(max_component, component[i]);
			}

			return max_component;
		}

		/*
		[[nodiscard]] constexpr bool empty() const noexcept
		{
			for (auto value : component) { if (!value) return true; }
			return false;
		}

		constexpr void zero() noexcept
		{
			component.fill(0);
		}
		*/

	};

	template<std::convertible_to<std::size_t>... ComponentType>
	Extent(ComponentType...) -> Extent<sizeof...(ComponentType)>;

	template<std::size_t Dimension>
	Extent(std::array<std::size_t, Dimension>) -> Extent<Dimension>;

	//视图数据
	template<typename IndexType, std::size_t MaxSize>
	struct [[nodiscard]] ViewData
	{
		using index_type = IndexType;

		std::array<index_type, MaxSize> index_array{};
		std::size_t offset{};
		std::size_t size{};

		[[nodiscard]] constexpr index_type operator[](std::size_t i) const noexcept { return index_array[offset + i]; }

		[[nodiscard]] constexpr auto begin() const noexcept { return index_array.begin() + offset; }
		[[nodiscard]] constexpr auto end() const noexcept { return index_array.begin() + offset + size; }

		[[nodiscard]] constexpr auto rbegin() const noexcept { return std::reverse_iterator{ index_array.begin() + offset + size }; }
		[[nodiscard]] constexpr auto rend() const noexcept { return std::reverse_iterator{ index_array.begin() + offset }; }

		template<std::size_t NewMaxSize>
		[[nodiscard]] static constexpr auto make_index_array() noexcept
		{
			return std::array<index_type, NewMaxSize>{};
		}

		template<std::size_t NewMaxSize>
		[[nodiscard]] static constexpr auto make_index_array(index_type first_index) noexcept
		{
			return std::array<index_type, NewMaxSize>{ first_index };
		}

		template<std::size_t NewMaxSize>
		[[nodiscard]] static constexpr auto make_view_data(std::array<index_type, NewMaxSize> index_array,
			std::size_t offset, std::size_t size) noexcept
		{
			return ViewData<index_type, NewMaxSize>{ index_array, offset, size };
		}
	};

	template<typename IndexType, std::size_t MaxSize>
	ViewData(std::array<IndexType, MaxSize>, std::size_t, std::size_t) -> ViewData<IndexType, MaxSize>;

}
