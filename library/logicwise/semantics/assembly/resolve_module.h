// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/semantics/tag.h>


//逻辑导向::细节
namespace logicwise::detail
{
	//语义 semantics================================================================================

	template<typename MaterialAgent, typename ModuleComponent> struct module_resolver;

	template<typename MaterialAgent, typename ModuleComponent>
		requires ConcreteOrganizationForm<MaterialAgent>&& PackableMaterialFeeding<MaterialAgent>
	struct module_resolver<MaterialAgent, ModuleComponent>
	{
		struct module
			: ModuleComponent::elementwise
			, ModuleComponent::elementwise_with_index
			, ModuleComponent::rangewise
			, ModuleComponent::rangewise_with_index
		{};
	};

	template<typename MaterialAgent, typename ModuleComponent>
		requires ConcreteOrganizationForm<MaterialAgent>&& NonPackableMaterialFeeding<MaterialAgent>
	struct module_resolver<MaterialAgent, ModuleComponent>
	{
		struct module
			: ModuleComponent::elementwise
			, ModuleComponent::elementwise_with_index
		{};
	};

	template<typename MaterialAgent, typename ModuleComponent>
		requires VirtualOrganizationForm<MaterialAgent>&& PackableMaterialFeeding<MaterialAgent>
	struct module_resolver<MaterialAgent, ModuleComponent>
	{
		struct module
			: ModuleComponent::elementwise
			, ModuleComponent::rangewise
		{};
	};

	template<typename MaterialAgent, typename ModuleComponent>
		requires VirtualOrganizationForm<MaterialAgent>&& NonPackableMaterialFeeding<MaterialAgent>
	struct module_resolver<MaterialAgent, ModuleComponent>
	{
		struct module
			: ModuleComponent::elementwise
		{};
	};

	template<typename MaterialAgent, typename ModuleComponent>
	using resolve_module = typename module_resolver<MaterialAgent, ModuleComponent>::module;

}
