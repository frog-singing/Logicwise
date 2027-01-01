// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/arrangement/type.h>
#include <logicwise/semantics/padding/type_list_aligning_padding_translation.h>
#include <logicwise/semantics/padding/value_list_aligning_padding_translation.h>

#include "virtual_bipartite_material_inlet.h"
#include <utility> //用于 std::forward


namespace logicwise::detail
{
	template<typename ModeOption, typename Arrangement>
	struct bipartite_querying;
}


//逻辑导向::细节
namespace logicwise::detail
{
	//模式::查询 mode::query================================================================================

	template<typename ModeOption, ArrangementWithPadding Arrangement>
	struct bipartite_querying<ModeOption, Arrangement>
	{
		template<typename TypeA, typename TypeB>
		static constexpr auto with_padding()
		{
			using Translation = bipartite_type_list_aligning_padding_translation<TypeA, TypeB>;

			return virtual_bipartite_query_material_inlet
				::typewise<ModeOption, Arrangement, Translation>{};
		}

		template<auto ValueA, auto ValueB>
		static constexpr auto with_padding()
		{
			using Translation = bipartite_value_list_aligning_padding_translation<ValueA, ValueB>;

			return virtual_bipartite_query_material_inlet
				::valuewise<ModeOption, Arrangement, Translation>{};
		}

		template<typename Type, auto Value>
		static constexpr auto with_padding()
		{
			using Translation = void;
			
			//using Translation = bipartite_type_list_value_list_aligning_padding_translation<Type, Value>;

			return virtual_bipartite_query_material_inlet
				::type_value<ModeOption, Arrangement, Translation>{};
		}

		template<auto Value, typename Type>
		static constexpr auto with_padding()
		{
			using Translation = void;

			//using Translation = bipartite_value_list_type_list_aligning_padding_translation<Value, Type>;

			return virtual_bipartite_query_material_inlet
				::value_type<ModeOption, Arrangement, Translation>{};
		}

		//--------------------------------------------------------------------------------

		template<typename InstanceTypeA, typename InstanceTypeB>
		static constexpr auto with_padding(InstanceTypeA&& instanceA, InstanceTypeB&& instanceB)
		{
			using Translation = void;

			return virtual_bipartite_query_material_inlet
				::instancewise<ModeOption, Arrangement, Translation>{};
		}

		//--------------------------------------------------------------------------------

		template<typename Type, typename InstanceType>
		static constexpr auto with_padding(InstanceType&& instance)
		{
			using Translation = void;

			return virtual_bipartite_query_material_inlet
				::type_instance<ModeOption, Arrangement, Translation>{};
		}

		template<auto Value, typename InstanceType>
		static constexpr auto with_padding(InstanceType&& instance)
		{
			using Translation = void;

			return virtual_bipartite_query_material_inlet
				::value_instance<ModeOption, Arrangement, Translation>{};
		}

	};

}
