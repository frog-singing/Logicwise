// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#include <logicwise.h>
#include <logicwise_devkit.h>

#include <array> // std::array

#include <utility> // std::index_sequence, std::make_index_sequence
#include <cstddef> // std::size_t
#include <cassert> // assert
#include <iostream> // std::cout, std::boolalpha, std::endl


// Verifies internal self-consistency among index_count, unrank, valid_index, and traversers
// across all concrete and virtual arrangement primitives.
// If this file compiles and runs without errors, then all logical assertions have passed.

namespace logicwise::test
{
	using namespace logicwise::flatten_all;
	using namespace logicwise::devkit::arrangement;
	using namespace logicwise::devkit::index;

	// 1. Categorized arrangement pools --------------------------------------------------------------------------------

	using concrete_elementwise_arrangement_list = type_list<
		element,
		palindrome_element
	>;

	using concrete_fixed_arity_multipletwise_arrangement_list = type_list<
		permutation_pair, combination_pair, cartesian_power_pair,
		multichoose_pair, linear_adjacent_pair, circular_adjacent_pair,
		permutation_triplet, combination_triplet, cartesian_power_triplet,
		multichoose_triplet, linear_adjacent_triplet, circular_adjacent_triplet
	>;

	template<std::size_t Arity>
	using concrete_dynamic_arity_multipletwise_arrangement_list = type_list<
		permutation_multiplet<Arity>,
		combination_multiplet<Arity>,
		cartesian_power_multiplet<Arity>,
		multichoose_multiplet<Arity>,
		linear_adjacent_multiplet<Arity>,
		circular_adjacent_multiplet<Arity>
	>;

	using concrete_bipartite_arrangement_list = type_list<
		cartesian_product_pair,
		zip_pair_truncation,
		zip_pair_matching
	>;

	using concrete_dynamic_arity_multipartite_arrangement_list = type_list<
		cartesian_product_tuple,
		zip_tuple_truncation,
		zip_tuple_matching
	>;

	using virtual_bipartite_arrangement_list = type_list<
		zip_pair_padding
	>;

	using virtual_dynamic_arity_multipartite_arrangement_list = type_list<
		zip_tuple_padding
	>;

	// 2. Probe domain bounds --------------------------------------------------------------------------------

	inline constexpr std::size_t arity_limit{ 5 };					// Covers Arity = 0, 1, 2, 3, 4
	inline constexpr std::size_t fixed_arity_extent_limit{ 6 };		// Fixed-arity (scalar / 1..3D): covers 0..5
	inline constexpr std::size_t dynamic_arity_extent_limit{ 3 };	// Dynamic-arity Cartesian power (0..4D): covers 0..2

	using arity_range					= scalar_index_sequence<arity_limit>;
	using fixed_arity_extent_range		= scalar_index_sequence<fixed_arity_extent_limit>;
	using dynamic_arity_extent_range	= scalar_index_sequence<dynamic_arity_extent_limit>;

	template <std::size_t... I>
	constexpr auto make_extent_array(std::index_sequence<I...>) {
		return std::array<std::size_t, sizeof...(I)>{ I... };
	}

	inline constexpr auto fixed_arity_extent_array =
		make_extent_array(std::make_index_sequence<fixed_arity_extent_limit>{});

	// 3. Compile-time static contract checks --------------------------------------------------------------------------------

	static_assert(
		rangewise<all_of, element>::in<concrete_elementwise_arrangement_list>()
		.satisfies([] <typename Arrangement> { return CompleteConcreteElementwiseArrangement<Arrangement>; })
	);

	static_assert(
		rangewise<all_of, element>::in<concrete_fixed_arity_multipletwise_arrangement_list>()
		.satisfies([] <typename Arrangement> { return CompleteConcreteMultipletwiseArrangement<Arrangement>; })
	);

	static_assert(
		rangewise<all_of, element>::in<arity_range>()
		.satisfies([] <auto Arity> {
			return rangewise<all_of, element>::in<concrete_dynamic_arity_multipletwise_arrangement_list<Arity>>()
				.satisfies([] <typename Arrangement> { return CompleteConcreteMultipletwiseArrangement<Arrangement>; });
		})
	);

	static_assert(
		rangewise<all_of, element>::in<concrete_bipartite_arrangement_list>()
		.satisfies([] <typename Arrangement> { return CompleteConcreteMultipartiteArrangement<Arrangement>; })
	);

	static_assert(
		rangewise<all_of, element>::in<virtual_bipartite_arrangement_list>()
		.satisfies([] <typename Arrangement> { return CompleteVirtualMultipartiteArrangement<Arrangement>; })
	);

	static_assert(
		rangewise<all_of, cartesian_product_pair>
		::between<concrete_dynamic_arity_multipartite_arrangement_list, arity_range>()
		.satisfies([] <typename Factory, auto Arity> {
			return CompleteConcreteMultipartiteArrangement<typename Factory::template arrangement<Arity>>;
		})
	);

	static_assert(
		rangewise<all_of, cartesian_product_pair>
		::between<virtual_dynamic_arity_multipartite_arrangement_list, arity_range>()
		.satisfies([] <typename Factory, auto Arity> {
			return CompleteVirtualMultipartiteArrangement<typename Factory::template arrangement<Arity>>;
		})
	);

}

int main()
{
	using namespace logicwise::flatten_all;
	using namespace logicwise::devkit::arrangement;
	using namespace logicwise::devkit::index;
	using namespace logicwise::test;

	std::cout << std::boolalpha;

	// concrete elementwise
	bool concrete_elementwise_passed =
		rangewise<all_of, cartesian_product_pair>
		::between<concrete_elementwise_arrangement_list>(fixed_arity_extent_array)
		.satisfies([] <typename Arrangement>(std::size_t sample_size) {
			return verify_concrete_elementwise_arrangement<Arrangement>(Extent1D{ sample_size });
		});

	std::cout << "concrete elementwise passed: " << concrete_elementwise_passed << std::endl;

	// concrete fixed-arity multipletwise (pair & triplet)
	bool concrete_fixed_arity_multipletwise_passed =
		rangewise<all_of, cartesian_product_pair>
		::between<concrete_fixed_arity_multipletwise_arrangement_list>(fixed_arity_extent_array)
		.satisfies([] <typename Arrangement>(std::size_t sample_size) {
			return verify_concrete_multipletwise_arrangement<Arrangement>(Extent1D{ sample_size });
		});

	std::cout << "concrete fixed-arity multipletwise passed: " << concrete_fixed_arity_multipletwise_passed << std::endl;

	// concrete dynamic-arity multipletwise (multiplet<Arity> for Arity = 0..4, sample_size = 0..5)
	bool concrete_dynamic_arity_multipletwise_passed =
		rangewise<all_of, element>::in<arity_range>()
		.satisfies([] <auto Arity> {
			return rangewise<all_of, cartesian_product_pair>
				::between<concrete_dynamic_arity_multipletwise_arrangement_list<Arity>>(fixed_arity_extent_array)
				.satisfies([] <typename Arrangement>(std::size_t sample_size) {
					return verify_concrete_multipletwise_arrangement<Arrangement>(Extent1D{ sample_size });
				});
		});

	std::cout << "concrete dynamic-arity multipletwise passed: " << concrete_dynamic_arity_multipletwise_passed << std::endl;

	// concrete bipartite
	bool concrete_bipartite_passed =
		rangewise<all_of, element>::in<concrete_bipartite_arrangement_list>()
		.satisfies([] <typename Arrangement> {
			return rangewise<all_of, cartesian_power_multiplet<Arrangement::arity>>
				::template in<fixed_arity_extent_range>()
				.satisfies([] <std::size_t... Component> {
					return verify_concrete_multipartite_arrangement<Arrangement>(Extent{ Component... });
				});
		});

	std::cout << "concrete bipartite passed: " << concrete_bipartite_passed << std::endl;

	// concrete dynamic-arity multipartite
	bool concrete_dynamic_arity_multipartite_passed =
		rangewise<all_of, cartesian_product_pair>
		::between<concrete_dynamic_arity_multipartite_arrangement_list, arity_range>()
		.satisfies([] <typename Factory, auto Arity> {
			using Arrangement = typename Factory::template arrangement<Arity>;
			return rangewise<all_of, cartesian_power_multiplet<Arity>>
				::template in<dynamic_arity_extent_range>()
				.satisfies([] <std::size_t... Component> {
					return verify_concrete_multipartite_arrangement<Arrangement>(Extent{ Component... });
				});
		});

	std::cout << "concrete dynamic-arity multipartite passed: " << concrete_dynamic_arity_multipartite_passed << std::endl;

	// virtual bipartite
	bool virtual_bipartite_passed =
		rangewise<all_of, element>::in<virtual_bipartite_arrangement_list>()
		.satisfies([] <typename Arrangement> {
			return rangewise<all_of, cartesian_power_multiplet<Arrangement::arity>>
				::template in<fixed_arity_extent_range>()
				.satisfies([] <std::size_t... Component> {
					return verify_virtual_multipartite_arrangement<Arrangement>(Extent{ Component... });
				});
		});

	std::cout << "virtual bipartite passed: " << virtual_bipartite_passed << std::endl;

	// virtual dynamic-arity multipartite
	bool virtual_dynamic_arity_multipartite_passed =
		rangewise<all_of, cartesian_product_pair>
		::between<virtual_dynamic_arity_multipartite_arrangement_list, arity_range>()
		.satisfies([] <typename Factory, auto Arity> {
			using Arrangement = typename Factory::template arrangement<Arity>;
			return rangewise<all_of, cartesian_power_multiplet<Arity>>
				::template in<dynamic_arity_extent_range>()
				.satisfies([] <std::size_t... Component> {
					return verify_virtual_multipartite_arrangement<Arrangement>(Extent{ Component... });
				});
		});

	std::cout << "virtual dynamic-arity multipartite passed: " << virtual_dynamic_arity_multipartite_passed << std::endl;

	bool all_runtime_passed =
		concrete_elementwise_passed &&
		concrete_fixed_arity_multipletwise_passed &&
		concrete_dynamic_arity_multipletwise_passed &&
		concrete_bipartite_passed &&
		concrete_dynamic_arity_multipartite_passed &&
		virtual_bipartite_passed &&
		virtual_dynamic_arity_multipartite_passed;

	assert(all_runtime_passed);
	if (!all_runtime_passed) { return 1; }

	std::cout << std::endl << "Hello Logic!" << std::endl;
}
