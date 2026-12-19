// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/exosuit.h>
#include <logicwise/external_detail/list.h>
#include <logicwise/external_detail/vector_like.h>
#include <logicwise/arrangement/type.h>
#include <logicwise/semantics/padding/type_list_aligning_padding_translation.h>
#include <logicwise/semantics/padding/value_list_aligning_padding_translation.h>

#include "virtual_multipartite_material_inlet.h"
#include <utility> //用于 std::forward


namespace logicwise::detail
{
	template<typename ModeOption, typename Arrangement>
	struct multipartite_verification;
}


//逻辑导向::细节
namespace logicwise::detail
{
	//模式::验证 mode::verification================================================================================

	template<typename ModeOption, ArrangementWithPadding Arrangement>
	struct multipartite_verification<ModeOption, Arrangement>
	{
		template<typename... Pad>
			requires (sizeof...(Pad) > 0)
		static constexpr auto with_padding()
		{
			using Translation = multipartite_type_list_aligning_padding_translation<type_list<Pad...>>;

			return virtual_multipartite_verification_material_inlet
				::typewise<ModeOption, Arrangement, Translation::template with_arity>{};
		}

		template<auto... Pad>
			requires (sizeof...(Pad) > 0)
		static constexpr auto with_padding()
		{
			using Translation = multipartite_value_list_aligning_padding_translation<value_list<Pad...>>;

			return virtual_multipartite_verification_material_inlet
				::valuewise<ModeOption, Arrangement, Translation::template with_arity>{};
		}

		template<typename... PadType>
			requires (sizeof...(PadType) > 0)
		static constexpr auto with_padding(PadType&&... pad)
		{
			detail::explore_later<PadType...>();
			return false;

			/*
			using Translation = instancewise_aligning_padding_translation<as_type_list<PadType>...>;

			return virtual_multipartite_verification_material_inlet
				::instancewise<ModeOption, Arrangement, Translation::template with_arity>
				{ std::forward<PadType>(pad)... };
			*/

		}

		template<typename... Emptiness>
			requires (sizeof...(Emptiness) == 0)
		static constexpr auto with_padding()
		{
			static_assert(typewise::error_context<Emptiness...>,
				"[logicwise] Error: Too few arguments!\n"
				"Expected: at least one argument (type, value or instance).");

			return false;
		}

		template<typewise::List PadList>
		static constexpr auto with_packed_padding()
		{
			using Translation = multipartite_type_list_aligning_padding_translation<as_type_list<PadList>>;

			return virtual_multipartite_verification_material_inlet
				::typewise<ModeOption, Arrangement, Translation::template with_arity>{};
		}

		template<valuewise::List PadList>
		static constexpr auto with_packed_padding()
		{
			using Translation = multipartite_value_list_aligning_padding_translation<as_value_list<PadList>>;

			return virtual_multipartite_verification_material_inlet
				::valuewise<ModeOption, Arrangement, Translation::template with_arity>{};
		}

		template<VectorLike PadContainerType>
		static constexpr auto with_packed_padding(PadContainerType&& pad_container)
		{
			detail::explore_later<PadContainerType>();
			return false;

		}

		template<typename PackedPadding>
		static constexpr auto with_packed_padding()
		{
			static_assert(typewise::error_context<PackedPadding>,
				"[logicwise] Error: Incompatible packed padding!\n"
				"Expected: pure type list or pure value list.");

			return false;
		}

		template<typename PadContainerType>
		static constexpr auto with_packed_padding(PadContainerType&&)
		{
			static_assert(typewise::error_context<PadContainerType>,
				"[logicwise] Error: Incompatible pad container!\n"
				"Expected: vector-like container.");

			return false;
		}

	};

}
