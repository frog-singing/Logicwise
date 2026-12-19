// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/arrangement/type.h>
#include <logicwise/index/type.h>


//排布 arrangement================================================================================

//逻辑导向::开发套件::排布
namespace logicwise::devkit::arrangement
{
	using logicwise::detail::elementwise_arrangement_tag;
	using logicwise::detail::multipletwise_arrangement_tag;
	using logicwise::detail::bipartite_arrangement_tag;
	using logicwise::detail::multipartite_arrangement_tag;
	using logicwise::detail::uninstantiated_arrangement_tag;
	using logicwise::detail::arrangement_with_padding_tag;

}


//逻辑导向::开发套件::索引
namespace logicwise::devkit::index
{
	using logicwise::detail::Extent;
	using logicwise::detail::Extent0D;
	using logicwise::detail::Extent1D;
	using logicwise::detail::Extent2D;

	using logicwise::detail::IndexTraitScalar;

	using logicwise::detail::IndexTrait;
	using logicwise::detail::IndexTrait0D;
	using logicwise::detail::IndexTrait1D;
	using logicwise::detail::IndexTrait2D;

	using logicwise::detail::IndexPadding;
	using logicwise::detail::IndexTraitPadding;
	using logicwise::detail::IndexTraitPadding0D;
	using logicwise::detail::IndexTraitPadding1D;
	using logicwise::detail::IndexTraitPadding2D;

}
