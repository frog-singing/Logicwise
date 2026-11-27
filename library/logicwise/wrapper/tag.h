// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <concepts> //用于 std::convertible_to，C++20标准


//逻辑导向::细节
namespace logicwise::detail
{
	//包装器 wrapper================================================================================

	//包装器标签
	struct wrapper_tag {};
	struct tolerance_class_wrapper_tag : wrapper_tag {}; //相容类包装器
		struct equivalence_class_wrapper_tag : tolerance_class_wrapper_tag {}; //等价类包装器
	struct tolerance_set_wrapper_tag : wrapper_tag {}; //相容集包装器
		struct set_wrapper_tag : tolerance_set_wrapper_tag {}; //集合包装器
			struct poset_wrapper_tag : set_wrapper_tag {}; //偏序集包装器
				struct chain_wrapper_tag : poset_wrapper_tag {}; //链包装器
				struct antichain_wrapper_tag : poset_wrapper_tag {}; //反链包装器

	//--------------------------------------------------------------------------------

	//包装器约束
	template <typename Object, typename Tag>
	concept WrapperOf =
		//std::derived_from<Tag, wrapper_tag> &&
		requires { requires std::derived_from<typename Object::wrapper_tag, Tag>; };

	template <typename Object> concept ToleranceClassWrapper = WrapperOf<Object, tolerance_class_wrapper_tag>;
		template <typename Object> concept EquivalenceClassWrapper = WrapperOf<Object, equivalence_class_wrapper_tag>;
	template <typename Object> concept ToleranceSetWrapper = WrapperOf<Object, tolerance_set_wrapper_tag>;
		template <typename Object> concept SetWrapper = WrapperOf<Object, set_wrapper_tag>;
			template <typename Object> concept PosetWrapper = WrapperOf<Object, poset_wrapper_tag>;
				template <typename Object> concept ChainWrapper = WrapperOf<Object, chain_wrapper_tag>;
				template <typename Object> concept AntichainWrapper = WrapperOf<Object, antichain_wrapper_tag>;

}
