// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/exosuit.h>
#include <logicwise/arrangement/type.h>
#include <logicwise/semantics/padding/type_list_aligning_padding_translation.h>
#include <logicwise/semantics/padding/value_list_aligning_padding_translation.h>

#include "virtual_bipartite_material_inlet.h"


namespace logicwise::detail
{
	template<typename ModeOption, typename Arrangement>
	struct bipartite_viewing;
}


//逻辑导向::细节
namespace logicwise::detail
{
	//模式::视图 mode::view================================================================================

	template<typename ModeOption, ArrangementWithPadding Arrangement>
	struct bipartite_viewing<ModeOption, Arrangement>
	{
		template<typename TypeA, typename TypeB>
		static constexpr auto with_padding()
		{
			using Translation = bipartite_type_list_aligning_padding_translation<TypeA, TypeB>;

			return virtual_bipartite_view_material_inlet
				::typewise<ModeOption, Arrangement, Translation>{};
		}

		template<auto ValueA, auto ValueB>
		static constexpr auto with_padding()
		{
			using Translation = bipartite_value_list_aligning_padding_translation<ValueA, ValueB>;

			return virtual_bipartite_view_material_inlet
				::valuewise<ModeOption, Arrangement, Translation>{};
		}

		template<typename Type, auto Value>
		static constexpr auto with_padding()
		{
			using Translation = void;
			
			//using Translation = bipartite_type_list_value_list_aligning_padding_translation<Type, Value>;

			return virtual_bipartite_view_material_inlet
				::type_value<ModeOption, Arrangement, Translation>{};
		}

		template<auto Value, typename Type>
		static constexpr auto with_padding()
		{
			using Translation = void;

			//using Translation = bipartite_value_list_type_list_aligning_padding_translation<Value, Type>;

			return virtual_bipartite_view_material_inlet
				::value_type<ModeOption, Arrangement, Translation>{};
		}

		//--------------------------------------------------------------------------------

		template<typename InstanceTypeA, typename InstanceTypeB>
		static constexpr auto with_padding(InstanceTypeA&&, InstanceTypeB&&)
		{
			static_assert(typewise::error_context<InstanceTypeA, InstanceTypeB>,
				"[logicwise] Instance view not supported.\n"
				"Hint: try 'with_padding<ValueA, ValueB>()'\n"
				"instead of 'with_padding(instanceA, instanceB)',\n"
				"  where <ValueA, ValueB> must be NTTPs (non-type template parameters).");

			return false;
		}

		//--------------------------------------------------------------------------------

		template<typename Type, typename InstanceType>
		static constexpr auto with_padding(InstanceType&&)
		{
			static_assert(typewise::error_context<InstanceType>,
				"[logicwise] Instance view not supported.\n"
				"Hint: try 'with_padding<Type, Value>()' or 'with_padding<Value, Type>()'\n"
				"instead of 'with_padding<Type>(instance)',\n"
				"  where Value must be an NTTP (non-type template parameter).");

			return false;
		}

		template<auto Value, typename InstanceType>
		static constexpr auto with_padding(InstanceType&&)
		{
			static_assert(typewise::error_context<InstanceType>,
				"[logicwise] Instance view not supported.\n"
				"Hint: try 'with_padding<ValueA, ValueB>()'\n"
				"instead of 'with_padding<Value>(instance)',\n"
				"  where <ValueA, ValueB> must be NTTPs (non-type template parameters).");

			return false;
		}

	};

}
