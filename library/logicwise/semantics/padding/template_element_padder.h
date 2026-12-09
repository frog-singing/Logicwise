// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <cstddef> //用于 std::size_t


//逻辑导向::细节
namespace logicwise::detail
{
    //语义::填充 semantics::padding================================================================================

    struct template_element_padder
    {
        //类型维度填充
        template<bool ShouldPad, typename Pad, typename TypeList, std::size_t ScalarIndex>
        struct type_list_padding
        {
			using element = Pad;
        };

        template<typename Pad, typename TypeList, std::size_t ScalarIndex>
        struct type_list_padding<false, Pad, TypeList, ScalarIndex>
        {
			using element = typename TypeList::template element<ScalarIndex>;
        };

        template<bool ShouldPad, typename Pad, typename TypeList, std::size_t ScalarIndex>
		using actual_type = typename type_list_padding<ShouldPad, Pad, TypeList, ScalarIndex>::element;

		//值维度填充
		template<bool ShouldPad, auto Pad, typename ValueList, std::size_t ScalarIndex>
        struct value_list_padding
        {
			static constexpr auto element = Pad;
        };

        template<auto Pad, typename ValueList, std::size_t ScalarIndex>
        struct value_list_padding<false, Pad, ValueList, ScalarIndex>
        {
			static constexpr auto element = ValueList::template element<ScalarIndex>;
        };

        template<bool ShouldPad, auto Pad, typename ValueList, std::size_t ScalarIndex>
        static constexpr auto actual_value = value_list_padding<ShouldPad, Pad, ValueList, ScalarIndex>::element;

    };

}
