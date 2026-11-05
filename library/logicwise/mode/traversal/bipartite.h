// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/exosuit.h>
#include <logicwise/external_detail/list.h>
#include <logicwise/external_detail/vector_like.h>
#include <logicwise/index/sampler.h>
#include <logicwise/semantics/static_container_size.h>
#include <logicwise/semantics/vector_like_container.h>
#include "template/loop.h"
#include "instance/loop.h"
#include <utility> //用于 std::forward
#include <functional> //用于 std::invoke
#include <ranges> //用于 std::ranges，C++20标准


namespace logicwise::detail
{
	template<typename ModeOption, typename Arrangement>
	class bipartite_traversal;
}


//逻辑维度::细节
namespace logicwise::detail
{
	//模式::遍历 mode::traversal================================================================================

	template<typename ModeOption, typename Arrangement>
	class bipartite_traversal
	{
	public:
		template<typename WrapperInstanceA, typename WrapperInstanceB>
			requires (typewise::List<WrapperInstanceA> || valuewise::List<WrapperInstanceA>) &&
		(typewise::List<WrapperInstanceB> || valuewise::List<WrapperInstanceB>)
		[[nodiscard]] static constexpr auto between()
		{
			return between_wrapper<WrapperInstanceA, WrapperInstanceB>{};
		}

		template<VectorLike ContainerTypeA, VectorLike ContainerTypeB>
		[[nodiscard]] static constexpr auto between(ContainerTypeA&& containerA, ContainerTypeB&& containerB)
		{
			return between_container<ContainerTypeA, ContainerTypeB>
			{ std::forward<ContainerTypeA>(containerA), std::forward<ContainerTypeB>(containerB) };
		}

		template<typename WrapperInstance, VectorLike ContainerType>
			requires typewise::List<WrapperInstance> || valuewise::List<WrapperInstance>
		[[nodiscard]] static constexpr auto between(ContainerType&& container)
		{
			return between_wrapper_and_container<WrapperInstance, ContainerType>
			{ std::forward<ContainerType>(container) };
		}

		template<typename WrapperInstanceA, typename WrapperInstanceB>
		static constexpr auto between()
		{
			static_assert(dependent_false_v<WrapperInstanceA, WrapperInstanceB>,
				"[logicwise] Error: Incompatible <WrapperInstance>!\n"
				"Expected: pure type list or pure value list.");

			return false;
		}

		template<typename ContainerTypeA, typename ContainerTypeB>
		static constexpr auto between(ContainerTypeA&&, ContainerTypeB&&)
		{
			static_assert(dependent_false_v<ContainerTypeA, ContainerTypeB>,
				"[logicwise] Error: Incompatible container!\n"
				"Expected: vector-like container.");

			return false;
		}

		template<typename WrapperInstance, typename ContainerType>
		static constexpr auto between(ContainerType&&)
		{
			static_assert(dependent_false_v<WrapperInstance, ContainerType>,
				"[logicwise] Error: Incompatible <WrapperInstance> or container!\n"
				"Expected <WrapperInstance>: pure type list or pure value list.\n"
				"Expected container: vector-like container.");

			return false;
		}


	private:
		using extent_type = typename Arrangement::extent_type;
		using IndexTraverserType = typename ModeOption::template index_traverser<Arrangement>;
		using ActualIndexType = decltype(std::declval<IndexTraverserType>().state());

		template<typename WrapperInstanceA, typename WrapperInstanceB>
		struct between_wrapper
		{
            static constexpr void execute                   (auto&&) noexcept {}
            static constexpr void execute_with_index        (auto&&) noexcept {}
            static constexpr void execute_until             (auto&&) noexcept {}
            static constexpr void execute_until_with_index  (auto&&) noexcept {}
            static constexpr void execute_while             (auto&&) noexcept {}
            static constexpr void execute_while_with_index  (auto&&) noexcept {}

		};

		template<typewise::List TypeListA, typewise::List TypeListB>
			requires TraversableExtent <
				Arrangement,
				extent_type{ as_type_list<TypeListA>::size, as_type_list<TypeListB>::size }
			>
		struct between_wrapper<TypeListA, TypeListB>
		{
			using ListA = as_type_list<TypeListA>;
			using ListB = as_type_list<TypeListB>;
			static constexpr extent_type Extent{ ListA::size, ListB::size };
			static constexpr auto ProbeIndex = probe_index<Arrangement, Extent>;
			using ProbeTypeI = typename ListA::template element<ProbeIndex[0]>;
			using ProbeTypeJ = typename ListB::template element<ProbeIndex[1]>;

			template<typename OperationType>
                requires requires(OperationType&& operation)
            {
                std::forward<OperationType>(operation)
                    .template operator() < ProbeTypeI, ProbeTypeJ > ();
            }
            static constexpr void execute(OperationType&& operation)
            {
				template_traversal_loop::execute<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> {
                        operation.template operator() <
							typename ListA::template element<Index[0]>,
							typename ListB::template element<Index[1]>
						> ();
				    });
            }

			template<typename OperationType>
                requires requires(OperationType&& operation)
            {
                std::forward<OperationType>(operation)
                    .template operator() < ProbeIndex, ProbeTypeI, ProbeTypeJ > ();
            }
            static constexpr void execute_with_index(OperationType&& operation)
            {
				template_traversal_loop::execute<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> {
                        operation.template operator() <
							Index,
							typename ListA::template element<Index[0]>,
							typename ListB::template element<Index[1]>
						> ();
				    });
            }

            template<typename OperationType>
                requires requires(OperationType&& operation)
            {
                bool{ std::forward<OperationType>(operation)
                    .template operator() < ProbeTypeI, ProbeTypeJ > () };
            }
            static constexpr void execute_until(OperationType&& operation)
            {
                template_traversal_loop::execute_until<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> { return
                        operation.template operator() <
							typename ListA::template element<Index[0]>,
							typename ListB::template element<Index[1]>
						> ();
				    });
            }

			template<typename OperationType>
                requires requires(OperationType&& operation)
            {
                bool{ std::forward<OperationType>(operation)
                    .template operator() < ProbeIndex, ProbeTypeI, ProbeTypeJ > () };
            }
            static constexpr void execute_until_with_index(OperationType&& operation)
            {
                template_traversal_loop::execute_until<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> { return
                        operation.template operator() <
							Index,
							typename ListA::template element<Index[0]>,
							typename ListB::template element<Index[1]>
						> ();
				    });
            }

			template<typename OperationType>
                requires requires(OperationType&& operation)
            {
                bool{ std::forward<OperationType>(operation)
                    .template operator() < ProbeTypeI, ProbeTypeJ > () };
            }
            static constexpr void execute_while(OperationType&& operation)
            {
                template_traversal_loop::execute_while<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> { return
                        operation.template operator() <
							typename ListA::template element<Index[0]>,
							typename ListB::template element<Index[1]>
						> ();
				    });
            }

			template<typename OperationType>
                requires requires(OperationType&& operation)
            {
                bool{ std::forward<OperationType>(operation)
                    .template operator() < ProbeIndex, ProbeTypeI, ProbeTypeJ > () };
            }
            static constexpr void execute_while_with_index(OperationType&& operation)
            {
                template_traversal_loop::execute_while<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> { return
                        operation.template operator() <
							Index,
							typename ListA::template element<Index[0]>,
							typename ListB::template element<Index[1]>
						> ();
				    });
            }

			template<typename OperationType>
			static constexpr void execute(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <typename TypeI, typename TypeJ>() { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_with_index(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <auto Index, typename TypeI, typename TypeJ>() { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_until(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <typename TypeI, typename TypeJ>() -> bool { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_until_with_index(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <auto Index, typename TypeI, typename TypeJ>() -> bool { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_while(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <typename TypeI, typename TypeJ>() -> bool { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_while_with_index(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <auto Index, typename TypeI, typename TypeJ>() -> bool { ... }");
			}

		};

		template<valuewise::List ValueListA, valuewise::List ValueListB>
			requires TraversableExtent <
				Arrangement,
				extent_type{ as_value_list<ValueListA>::size, as_value_list<ValueListB>::size }
			>
		struct between_wrapper<ValueListA, ValueListB>
		{
			using ListA = as_value_list<ValueListA>;
			using ListB = as_value_list<ValueListB>;
			static constexpr extent_type Extent{ ListA::size, ListB::size };
			static constexpr auto ProbeIndex = probe_index<Arrangement, Extent>;
			static constexpr auto ProbeValueI = ListA::template element<ProbeIndex[0]>;
			static constexpr auto ProbeValueJ = ListB::template element<ProbeIndex[1]>;

			template<typename OperationType>
                requires requires(OperationType&& operation)
            {
                std::forward<OperationType>(operation)
                    .template operator() < ProbeValueI, ProbeValueJ > ();
            }
            static constexpr void execute(OperationType&& operation)
            {
				template_traversal_loop::execute<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> {
                        operation.template operator() <
							ListA::template element<Index[0]>,
							ListB::template element<Index[1]>
						> ();
				    });
            }

			template<typename OperationType>
                requires requires(OperationType&& operation)
            {
                std::forward<OperationType>(operation)
                    .template operator() < ProbeIndex, ProbeValueI, ProbeValueJ > ();
            }
            static constexpr void execute_with_index(OperationType&& operation)
            {
				template_traversal_loop::execute<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> {
                        operation.template operator() <
							Index,
							ListA::template element<Index[0]>,
							ListB::template element<Index[1]>
						> ();
				    });
            }

            template<typename OperationType>
                requires requires(OperationType&& operation)
            {
                bool{ std::forward<OperationType>(operation)
                    .template operator() < ProbeValueI, ProbeValueJ > () };
            }
            static constexpr void execute_until(OperationType&& operation)
            {
                template_traversal_loop::execute_until<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> { return
                        operation.template operator() <
							ListA::template element<Index[0]>,
							ListB::template element<Index[1]>
						> ();
				    });
            }

			template<typename OperationType>
                requires requires(OperationType&& operation)
            {
                bool{ std::forward<OperationType>(operation)
                    .template operator() < ProbeIndex, ProbeValueI, ProbeValueJ > () };
            }
            static constexpr void execute_until_with_index(OperationType&& operation)
            {
                template_traversal_loop::execute_until<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> { return
                        operation.template operator() <
							Index,
							ListA::template element<Index[0]>,
							ListB::template element<Index[1]>
						> ();
				    });
            }

			template<typename OperationType>
                requires requires(OperationType&& operation)
            {
                bool{ std::forward<OperationType>(operation)
                    .template operator() < ProbeValueI, ProbeValueJ > () };
            }
            static constexpr void execute_while(OperationType&& operation)
            {
                template_traversal_loop::execute_while<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> { return
                        operation.template operator() <
							ListA::template element<Index[0]>,
							ListB::template element<Index[1]>
						> ();
				    });
            }

			template<typename OperationType>
                requires requires(OperationType&& operation)
            {
                bool{ std::forward<OperationType>(operation)
                    .template operator() < ProbeIndex, ProbeValueI, ProbeValueJ > () };
            }
            static constexpr void execute_while_with_index(OperationType&& operation)
            {
                template_traversal_loop::execute_while<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> { return
                        operation.template operator() <
							Index,
							ListA::template element<Index[0]>,
							ListB::template element<Index[1]>
						> ();
				    });
            }

			template<typename OperationType>
			static constexpr void execute(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <auto ValueI, auto ValueJ>() { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_with_index(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <auto Index, auto ValueI, auto ValueJ>() { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_until(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <auto ValueI, auto ValueJ>() -> bool { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_until_with_index(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <auto Index, auto ValueI, auto ValueJ>() -> bool { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_while(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <auto ValueI, auto ValueJ>() -> bool { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_while_with_index(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <auto Index, auto ValueI, auto ValueJ>() -> bool { ... }");
			}

		};

		template<typewise::List TypeList, valuewise::List ValueList>
			requires TraversableExtent <
				Arrangement,
				extent_type{ as_type_list<TypeList>::size, as_value_list<ValueList>::size }
			>
		struct between_wrapper<TypeList, ValueList>
		{
			using ListA = as_type_list<TypeList>;
			using ListB = as_value_list<ValueList>;
			static constexpr extent_type Extent{ ListA::size, ListB::size };
			static constexpr auto ProbeIndex = probe_index<Arrangement, Extent>;
			using ProbeTypeI = typename ListA::template element<ProbeIndex[0]>;
			static constexpr auto ProbeValueJ = ListB::template element<ProbeIndex[1]>;

			template<typename OperationType>
                requires requires(OperationType&& operation)
            {
                std::forward<OperationType>(operation)
                    .template operator() < ProbeTypeI, ProbeValueJ > ();
            }
            static constexpr void execute(OperationType&& operation)
            {
				template_traversal_loop::execute<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> {
                        operation.template operator() <
							typename ListA::template element<Index[0]>,
							ListB::template element<Index[1]>
						> ();
				    });
            }

			template<typename OperationType>
                requires requires(OperationType&& operation)
            {
                std::forward<OperationType>(operation)
                    .template operator() < ProbeIndex, ProbeTypeI, ProbeValueJ > ();
            }
            static constexpr void execute_with_index(OperationType&& operation)
            {
				template_traversal_loop::execute<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> {
                        operation.template operator() <
							Index,
							typename ListA::template element<Index[0]>,
							ListB::template element<Index[1]>
						> ();
				    });
            }

            template<typename OperationType>
                requires requires(OperationType&& operation)
            {
                bool{ std::forward<OperationType>(operation)
                    .template operator() < ProbeTypeI, ProbeValueJ > () };
            }
            static constexpr void execute_until(OperationType&& operation)
            {
                template_traversal_loop::execute_until<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> { return
                        operation.template operator() <
							typename ListA::template element<Index[0]>,
							ListB::template element<Index[1]>
						> ();
				    });
            }

			template<typename OperationType>
                requires requires(OperationType&& operation)
            {
                bool{ std::forward<OperationType>(operation)
                    .template operator() < ProbeIndex, ProbeTypeI, ProbeValueJ > () };
            }
            static constexpr void execute_until_with_index(OperationType&& operation)
            {
                template_traversal_loop::execute_until<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> { return
                        operation.template operator() <
							Index,
							typename ListA::template element<Index[0]>,
							ListB::template element<Index[1]>
						> ();
				    });
            }

			template<typename OperationType>
                requires requires(OperationType&& operation)
            {
                bool{ std::forward<OperationType>(operation)
                    .template operator() < ProbeTypeI, ProbeValueJ > () };
            }
            static constexpr void execute_while(OperationType&& operation)
            {
                template_traversal_loop::execute_while<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> { return
                        operation.template operator() <
							typename ListA::template element<Index[0]>,
							ListB::template element<Index[1]>
						> ();
				    });
            }

			template<typename OperationType>
                requires requires(OperationType&& operation)
            {
                bool{ std::forward<OperationType>(operation)
                    .template operator() < ProbeIndex, ProbeTypeI, ProbeValueJ > () };
            }
            static constexpr void execute_while_with_index(OperationType&& operation)
            {
                template_traversal_loop::execute_while<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> { return
                        operation.template operator() <
							Index,
							typename ListA::template element<Index[0]>,
							ListB::template element<Index[1]>
						> ();
				    });
            }

			template<typename OperationType>
			static constexpr void execute(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <typename TypeI, auto ValueJ>() { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_with_index(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <auto Index, typename TypeI, auto ValueJ>() { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_until(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <typename TypeI, auto ValueJ>() -> bool { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_until_with_index(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <auto Index, typename TypeI, auto ValueJ>() -> bool { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_while(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <typename TypeI, auto ValueJ>() -> bool { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_while_with_index(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <auto Index, typename TypeI, auto ValueJ>() -> bool { ... }");
			}

		};

		template<valuewise::List ValueList, typewise::List TypeList>
			requires TraversableExtent <
				Arrangement,
				extent_type{ as_value_list<ValueList>::size, as_type_list<TypeList>::size }
			>
		struct between_wrapper<ValueList, TypeList>
		{
			using ListA = as_value_list<ValueList>;
			using ListB = as_type_list<TypeList>;
			static constexpr extent_type Extent{ ListA::size, ListB::size };
			static constexpr auto ProbeIndex = probe_index<Arrangement, Extent>;
			static constexpr auto ProbeValueI = ListA::template element<ProbeIndex[0]>;
			using ProbeTypeJ = typename ListB::template element<ProbeIndex[1]>;
			
			template<typename OperationType>
                requires requires(OperationType&& operation)
            {
                std::forward<OperationType>(operation)
                    .template operator() < ProbeValueI, ProbeTypeJ > ();
            }
            static constexpr void execute(OperationType&& operation)
            {
				template_traversal_loop::execute<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> {
                        operation.template operator() <
							ListA::template element<Index[0]>,
							typename ListB::template element<Index[1]>
						> ();
				    });
            }

			template<typename OperationType>
                requires requires(OperationType&& operation)
            {
                std::forward<OperationType>(operation)
                    .template operator() < ProbeIndex, ProbeValueI, ProbeTypeJ > ();
            }
            static constexpr void execute_with_index(OperationType&& operation)
            {
				template_traversal_loop::execute<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> {
                        operation.template operator() <
							Index,
							ListA::template element<Index[0]>,
							typename ListB::template element<Index[1]>
						> ();
				    });
            }

            template<typename OperationType>
                requires requires(OperationType&& operation)
            {
                bool{ std::forward<OperationType>(operation)
                    .template operator() < ProbeValueI, ProbeTypeJ > () };
            }
            static constexpr void execute_until(OperationType&& operation)
            {
                template_traversal_loop::execute_until<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> { return
                        operation.template operator() <
							ListA::template element<Index[0]>,
							typename ListB::template element<Index[1]>
						> ();
				    });
            }

			template<typename OperationType>
                requires requires(OperationType&& operation)
            {
                bool{ std::forward<OperationType>(operation)
                    .template operator() < ProbeIndex, ProbeValueI, ProbeTypeJ > () };
            }
            static constexpr void execute_until_with_index(OperationType&& operation)
            {
                template_traversal_loop::execute_until<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> { return
                        operation.template operator() <
							Index,
							ListA::template element<Index[0]>,
							typename ListB::template element<Index[1]>
						> ();
				    });
            }

			template<typename OperationType>
                requires requires(OperationType&& operation)
            {
                bool{ std::forward<OperationType>(operation)
                    .template operator() < ProbeValueI, ProbeTypeJ > () };
            }
            static constexpr void execute_while(OperationType&& operation)
            {
                template_traversal_loop::execute_while<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> { return
                        operation.template operator() <
							ListA::template element<Index[0]>,
							typename ListB::template element<Index[1]>
						> ();
				    });
            }

			template<typename OperationType>
                requires requires(OperationType&& operation)
            {
                bool{ std::forward<OperationType>(operation)
                    .template operator() < ProbeIndex, ProbeValueI, ProbeTypeJ > () };
            }
            static constexpr void execute_while_with_index(OperationType&& operation)
            {
                template_traversal_loop::execute_while<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> { return
                        operation.template operator() <
							Index,
							ListA::template element<Index[0]>,
							typename ListB::template element<Index[1]>
						> ();
				    });
            }

			template<typename OperationType>
			static constexpr void execute(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <auto ValueI, typename TypeJ>() { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_with_index(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <auto Index, auto ValueI, typename TypeJ>() { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_until(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <auto ValueI, typename TypeJ>() -> bool { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_until_with_index(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <auto Index, auto ValueI, typename TypeJ>() -> bool { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_while(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <auto ValueI, typename TypeJ>() -> bool { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_while_with_index(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <auto Index, auto ValueI, typename TypeJ>() -> bool { ... }");
			}

		};

		//--------------------------------------------------------------------------------

		template<typename ContainerTypeA, typename ContainerTypeB>
		struct between_container
		{
			using ContainerTraitA = vector_like_container_trait<ContainerTypeA>;

			using StoredInstanceTypeA		= typename ContainerTraitA::stored_instance_type;
			using StoredContainerTypeA		= typename ContainerTraitA::stored_container_type;
			using ExpectedContainerTypeA	= typename ContainerTraitA::expected_container_type;

			using ContainerTraitB = vector_like_container_trait<ContainerTypeB>;

			using StoredInstanceTypeB		= typename ContainerTraitB::stored_instance_type;
			using StoredContainerTypeB		= typename ContainerTraitB::stored_container_type;
			using ExpectedContainerTypeB	= typename ContainerTraitB::expected_container_type;

			const StoredContainerTypeA containerA;
			const StoredContainerTypeB containerB;

			between_container() = delete; //禁用默认构造函数

			explicit constexpr between_container(
				ExpectedContainerTypeA containerA, ExpectedContainerTypeB containerB) noexcept
				: containerA{ ContainerTraitA::cast_container(static_cast<ExpectedContainerTypeA>(containerA)) }
				, containerB{ ContainerTraitB::cast_container(static_cast<ExpectedContainerTypeB>(containerB)) }
			{}

            template<typename OperationType>
                requires requires(OperationType&& operation,
			const StoredInstanceTypeA& instance_i, const StoredInstanceTypeB& instance_j)
            {
                std::invoke(std::forward<OperationType>(operation), instance_i, instance_j);
            }
            constexpr void execute(OperationType&& operation) const
            {
                extent_type extent{ std::ranges::size(containerA), std::ranges::size(containerB) };

                instance_traversal_loop::execute<Arrangement, IndexTraverserType>(extent,
                    [&] (auto&& index) {
                        std::invoke(operation, containerA[index[0]], containerB[index[1]]);
                    });
            }

			template<typename OperationType>
                requires requires(OperationType&& operation, ActualIndexType index,
			const StoredInstanceTypeA& instance_i, const StoredInstanceTypeB& instance_j)
            {
                std::invoke(std::forward<OperationType>(operation), static_cast<ActualIndexType>(index),
					instance_i, instance_j);
            }
            constexpr void execute_with_index(OperationType&& operation) const
            {
                extent_type extent{ std::ranges::size(containerA), std::ranges::size(containerB) };

                instance_traversal_loop::execute<Arrangement, IndexTraverserType>(extent,
                    [&] (auto&& index) {
						auto& instance_i = containerA[index[0]];
						auto& instance_j = containerB[index[1]];
                        std::invoke(operation, std::forward<decltype(index)>(index), instance_i, instance_j);
                    });
            }

            template<typename OperationType>
                requires requires(OperationType&& operation,
			const StoredInstanceTypeA& instance_i, const StoredInstanceTypeB& instance_j)
			{
                bool{ std::invoke(std::forward<OperationType>(operation), instance_i, instance_j) };
            }
            constexpr void execute_until(OperationType&& operation) const
            {
                extent_type extent{ std::ranges::size(containerA), std::ranges::size(containerB) };

                instance_traversal_loop::execute_until<Arrangement, IndexTraverserType>(extent,
                    [&] (auto&& index) { return
                        std::invoke(operation, containerA[index[0]], containerB[index[1]]);
                    });
            }

			template<typename OperationType>
                requires requires(OperationType&& operation, ActualIndexType index,
			const StoredInstanceTypeA& instance_i, const StoredInstanceTypeB& instance_j)
			{
                bool{ std::invoke(std::forward<OperationType>(operation), static_cast<ActualIndexType>(index),
					instance_i, instance_j) };
            }
            constexpr void execute_until_with_index(OperationType&& operation) const
            {
                extent_type extent{ std::ranges::size(containerA), std::ranges::size(containerB) };

                instance_traversal_loop::execute_until<Arrangement, IndexTraverserType>(extent,
                    [&] (auto&& index) {
						auto& instance_i = containerA[index[0]];
						auto& instance_j = containerB[index[1]];
						return std::invoke(operation, std::forward<decltype(index)>(index), instance_i, instance_j);
                    });
            }

			template<typename OperationType>
                requires requires(OperationType&& operation,
			const StoredInstanceTypeA& instance_i, const StoredInstanceTypeB& instance_j)
			{
                bool{ std::invoke(std::forward<OperationType>(operation), instance_i, instance_j) };
            }
            constexpr void execute_while(OperationType&& operation) const
            {
                extent_type extent{ std::ranges::size(containerA), std::ranges::size(containerB) };

                instance_traversal_loop::execute_while<Arrangement, IndexTraverserType>(extent,
                    [&] (auto&& index) { return
                        std::invoke(operation, containerA[index[0]], containerB[index[1]]);
                    });
            }

			template<typename OperationType>
                requires requires(OperationType&& operation, ActualIndexType index,
			const StoredInstanceTypeA& instance_i, const StoredInstanceTypeB& instance_j)
			{
                bool{ std::invoke(std::forward<OperationType>(operation), static_cast<ActualIndexType>(index),
					instance_i, instance_j) };
            }
            constexpr void execute_while_with_index(OperationType&& operation) const
            {
                extent_type extent{ std::ranges::size(containerA), std::ranges::size(containerB) };

                instance_traversal_loop::execute_while<Arrangement, IndexTraverserType>(extent,
                    [&] (auto&& index) {
						auto& instance_i = containerA[index[0]];
						auto& instance_j = containerB[index[1]];
						return std::invoke(operation, std::forward<decltype(index)>(index), instance_i, instance_j);
                    });
            }

			template<typename OperationType>
			static constexpr void execute(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] (auto&& instance_i, auto&& instance_j) { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_with_index(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] (auto&& index, auto&& instance_i, auto&& instance_j) { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_until(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] (auto&& instance_i, auto&& instance_j) -> bool { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_until_with_index(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] (auto&& index, auto&& instance_i, auto&& instance_j) -> bool { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_while(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] (auto&& instance_i, auto&& instance_j) -> bool { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_while_with_index(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] (auto&& index, auto&& instance_i, auto&& instance_j) -> bool { ... }");
			}

		};

		//--------------------------------------------------------------------------------

		template<typename WrapperInstance, typename ContainerType>
		struct between_wrapper_and_container
		{
			explicit constexpr between_wrapper_and_container(auto&&) noexcept {}

            static constexpr void execute                   (auto&&) noexcept {}
            static constexpr void execute_with_index        (auto&&) noexcept {}
            static constexpr void execute_until             (auto&&) noexcept {}
            static constexpr void execute_until_with_index  (auto&&) noexcept {}
            static constexpr void execute_while             (auto&&) noexcept {}
            static constexpr void execute_while_with_index  (auto&&) noexcept {}

		};
		
		template<typewise::List TypeList, typename ContainerType>
			requires TraversableExtent <
				Arrangement,
				extent_type{ as_type_list<TypeList>::size, static_container_size<ContainerType> }
			>
		struct between_wrapper_and_container<TypeList, ContainerType>
		{
			using List = as_type_list<TypeList>;
			static constexpr auto ContainerSize = static_container_size<ContainerType>;
			static constexpr extent_type Extent{ List::size, ContainerSize };
			static constexpr auto ProbeIndex = probe_index<Arrangement, Extent>;
			using ProbeTypeI = typename List::template element<ProbeIndex[0]>;

			using ContainerTrait = vector_like_container_trait<ContainerType>;

			using StoredInstanceType	= typename ContainerTrait::stored_instance_type;
			using StoredContainerType	= typename ContainerTrait::stored_container_type;
			using ExpectedContainerType	= typename ContainerTrait::expected_container_type;

			const StoredContainerType container;

			between_wrapper_and_container() = delete; //禁用默认构造函数

			explicit constexpr between_wrapper_and_container(ExpectedContainerType container) noexcept
				: container{ ContainerTrait::cast_container(static_cast<ExpectedContainerType>(container)) } {}

			template<typename OperationType>
                requires requires(OperationType&& operation, const StoredInstanceType& instance_j)
            {
                std::forward<OperationType>(operation)
                    .template operator() < ProbeTypeI > (instance_j);
            }
            constexpr void execute(OperationType&& operation) const
            {
				template_traversal_loop::execute<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> {
						operation.template operator()
						< typename List::template element<Index[0]> >
						(container[Index[1]]);
				    });
            }

			template<typename OperationType>
                requires requires(OperationType&& operation, const StoredInstanceType& instance_j)
            {
                std::forward<OperationType>(operation)
                    .template operator() < ProbeIndex, ProbeTypeI > (instance_j);
            }
            constexpr void execute_with_index(OperationType&& operation) const
            {
				template_traversal_loop::execute<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> {
						operation.template operator()
						<
							Index,
							typename List::template element<Index[0]>
						>
						(container[Index[1]]);
				    });
            }

            template<typename OperationType>
                requires requires(OperationType&& operation, const StoredInstanceType& instance_j)
            {
                bool{ std::forward<OperationType>(operation)
                    .template operator() < ProbeTypeI > (instance_j) };
            }
            constexpr void execute_until(OperationType&& operation) const
            {
				template_traversal_loop::execute_until<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> { return
						operation.template operator()
						< typename List::template element<Index[0]> >
						(container[Index[1]]);
				    });
            }

			template<typename OperationType>
                requires requires(OperationType&& operation, const StoredInstanceType& instance_j)
            {
                bool{ std::forward<OperationType>(operation)
                    .template operator() < ProbeIndex, ProbeTypeI > (instance_j) };
            }
            constexpr void execute_until_with_index(OperationType&& operation) const
            {
				template_traversal_loop::execute_until<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> { return
						operation.template operator()
						<
							Index,
							typename List::template element<Index[0]>
						>
						(container[Index[1]]);
				    });
            }

			template<typename OperationType>
                requires requires(OperationType&& operation, const StoredInstanceType& instance_j)
            {
                bool{ std::forward<OperationType>(operation)
                    .template operator() < ProbeTypeI > (instance_j) };
            }
            constexpr void execute_while(OperationType&& operation) const
            {
				template_traversal_loop::execute_while<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> { return
						operation.template operator()
						< typename List::template element<Index[0]> >
						(container[Index[1]]);
				    });
            }

			template<typename OperationType>
                requires requires(OperationType&& operation, const StoredInstanceType& instance_j)
            {
                bool{ std::forward<OperationType>(operation)
                    .template operator() < ProbeIndex, ProbeTypeI > (instance_j) };
            }
            constexpr void execute_while_with_index(OperationType&& operation) const
            {
				template_traversal_loop::execute_while<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> { return
						operation.template operator()
						<
							Index,
							typename List::template element<Index[0]>
						>
						(container[Index[1]]);
				    });
            }

			template<typename OperationType>
			static constexpr void execute(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <typename TypeI>(auto&& instance_j) { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_with_index(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <auto Index, typename TypeI>(auto&& instance_j) { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_until(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <typename TypeI>(auto&& instance_j) -> bool { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_until_with_index(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <auto Index, typename TypeI>(auto&& instance_j) -> bool { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_while(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <typename TypeI>(auto&& instance_j) -> bool { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_while_with_index(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <auto Index, typename TypeI>(auto&& instance_j) -> bool { ... }");
			}

		};
		
		template<valuewise::List ValueList, typename ContainerType>
			requires TraversableExtent <
				Arrangement,
				extent_type{ as_value_list<ValueList>::size, static_container_size<ContainerType> }
			>
		struct between_wrapper_and_container<ValueList, ContainerType>
		{
			using List = as_value_list<ValueList>;
			static constexpr auto ContainerSize = static_container_size<ContainerType>;
			static constexpr extent_type Extent{ List::size, ContainerSize };
			static constexpr auto ProbeIndex = probe_index<Arrangement, Extent>;
			static constexpr auto ProbeValueI = List::template element<ProbeIndex[0]>;

			using ContainerTrait = vector_like_container_trait<ContainerType>;

			using StoredInstanceType	= typename ContainerTrait::stored_instance_type;
			using StoredContainerType	= typename ContainerTrait::stored_container_type;
			using ExpectedContainerType	= typename ContainerTrait::expected_container_type;

			const StoredContainerType container;

			between_wrapper_and_container() = delete; //禁用默认构造函数

			explicit constexpr between_wrapper_and_container(ExpectedContainerType container) noexcept
				: container{ ContainerTrait::cast_container(static_cast<ExpectedContainerType>(container)) } {}

			template<typename OperationType>
                requires requires(OperationType&& operation, const StoredInstanceType& instance_j)
            {
                std::forward<OperationType>(operation)
                    .template operator() < ProbeValueI > (instance_j);
            }
            constexpr void execute(OperationType&& operation) const
            {
				template_traversal_loop::execute<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> {
						operation.template operator()
						< List::template element<Index[0]> >
						(container[Index[1]]);
				    });
            }

			template<typename OperationType>
                requires requires(OperationType&& operation, const StoredInstanceType& instance_j)
            {
                std::forward<OperationType>(operation)
                    .template operator() < ProbeIndex, ProbeValueI > (instance_j);
            }
            constexpr void execute_with_index(OperationType&& operation) const
            {
				template_traversal_loop::execute<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> {
						operation.template operator()
						<
							Index,
							List::template element<Index[0]>
						>
						(container[Index[1]]);
				    });
            }

            template<typename OperationType>
                requires requires(OperationType&& operation, const StoredInstanceType& instance_j)
            {
                bool{ std::forward<OperationType>(operation)
                    .template operator() < ProbeValueI > (instance_j) };
            }
            constexpr void execute_until(OperationType&& operation) const
            {
				template_traversal_loop::execute_until<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> { return
						operation.template operator()
						< List::template element<Index[0]> >
						(container[Index[1]]);
				    });
            }
			
            template<typename OperationType>
                requires requires(OperationType&& operation, const StoredInstanceType& instance_j)
            {
                bool{ std::forward<OperationType>(operation)
                    .template operator() < ProbeIndex, ProbeValueI > (instance_j) };
            }
            constexpr void execute_until_with_index(OperationType&& operation) const
            {
				template_traversal_loop::execute_until<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> { return
						operation.template operator()
						<
							Index,
							List::template element<Index[0]>
						>
						(container[Index[1]]);
				    });
            }

            template<typename OperationType>
                requires requires(OperationType&& operation, const StoredInstanceType& instance_j)
            {
                bool{ std::forward<OperationType>(operation)
                    .template operator() < ProbeValueI > (instance_j) };
            }
            constexpr void execute_while(OperationType&& operation) const
            {
				template_traversal_loop::execute_while<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> { return
						operation.template operator()
						< List::template element<Index[0]> >
						(container[Index[1]]);
				    });
            }
			
            template<typename OperationType>
                requires requires(OperationType&& operation, const StoredInstanceType& instance_j)
            {
                bool{ std::forward<OperationType>(operation)
                    .template operator() < ProbeIndex, ProbeValueI > (instance_j) };
            }
            constexpr void execute_while_with_index(OperationType&& operation) const
            {
				template_traversal_loop::execute_while<Arrangement, IndexTraverserType, Extent>
					([&] <auto Index> { return
						operation.template operator()
						<
							Index,
							List::template element<Index[0]>
						>
						(container[Index[1]]);
				    });
            }

			template<typename OperationType>
			static constexpr void execute(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <auto ValueI>(auto&& instance_j) { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_with_index(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <auto Index, auto ValueI>(auto&& instance_j) { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_until(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <auto ValueI>(auto&& instance_j) -> bool { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_until_with_index(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <auto Index, auto ValueI>(auto&& instance_j) -> bool { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_while(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <auto ValueI>(auto&& instance_j) -> bool { ... }");
			}

			template<typename OperationType>
			static constexpr void execute_while_with_index(OperationType&&)
			{
				static_assert(dependent_false_v<OperationType>,
					"[logicwise] Error: Incompatible operation signature!\n"
					"Expected: [] <auto Index, auto ValueI>(auto&& instance_j) -> bool { ... }");
			}

		};

	};

}
