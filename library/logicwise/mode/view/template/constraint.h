// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once


//逻辑导向::细节
namespace logicwise::detail
{
	//模式::视图 mode::view================================================================================

	template<typename MaterialAgent, auto Data>
	struct template_view_constraint
	{
		using computation_operator = typename MaterialAgent::computation_operator;

		//仅写为 (Data.size == 0) || solvable<Data[...]> 无法将越界硬错误短路掉
		//若改为 (Data.size == 0) || requires { requires solvable<Data[...]> }
		//那么如果当 Data.size == 0，右侧 Data[...] 却合法时，依然可能实例化非法 lambda 导致硬错误
		//因此需要写成 if constexpr (Data.size == 0) 形式
		struct constraint
		{
			struct elementwise
			{
				template<typename Predicate>
				static constexpr bool valid_predicate_for_first_element = []{
					if constexpr (Data.size == 0) { return true; }
					else
					{
						return computation_operator::elementwise
							::template type_predicate_solver<Predicate>
							::template solvable<Data[0]>;
					}
				}();

				template<typename Predicate>
				static constexpr bool valid_predicate_for_last_element = []{
					if constexpr (Data.size == 0) { return true; }
					else
					{
						return computation_operator::elementwise
							::template type_predicate_solver<Predicate>
							::template solvable<Data[Data.size - 1]>;
					}
				}();

				template<typename HomogeneousRelation>
				static constexpr bool valid_homogeneous_relation = []{
					if constexpr (Data.size == 0) { return true; }
					else
					{
						return computation_operator::elementwise
							::template type_homogeneous_relation_solver<HomogeneousRelation>
							::template solvable<Data[0], Data[0]>;
					}
				}();

			};

			struct elementwise_with_index
			{
				template<typename Predicate>
				static constexpr bool valid_predicate = []{
					if constexpr (Data.size == 0) { return true; }
					else
					{
						return computation_operator::elementwise_with_index
							::template type_predicate_solver<Predicate>
							::template solvable<Data[0]>;
					}
				}();

			};

			struct rangewise
			{
				template<typename Predicate>
				static constexpr bool valid_predicate_for_first_element = []{
					if constexpr (Data.size == 0) { return true; }
					else
					{
						return computation_operator::rangewise
							::template type_predicate_solver<Predicate>
							::template solvable<Data[0]>;
					}
				}();

				template<typename Predicate>
				static constexpr bool valid_predicate_for_last_element = []{
					if constexpr (Data.size == 0) { return true; }
					else
					{
						return computation_operator::rangewise
							::template type_predicate_solver<Predicate>
							::template solvable<Data[Data.size - 1]>;
					}
				}();

				template<typename HomogeneousRelation>
				static constexpr bool valid_homogeneous_relation = []{
					if constexpr (Data.size == 0) { return true; }
					else
					{
						return computation_operator::rangewise
							::template type_homogeneous_relation_solver<HomogeneousRelation>
							::template solvable<Data[0], Data[0]>;
					}
				}();

			};

			struct rangewise_with_index
			{
				template<typename Predicate>
				static constexpr bool valid_predicate = []{
					if constexpr (Data.size == 0) { return true; }
					else
					{
						return computation_operator::rangewise_with_index
							::template type_predicate_solver<Predicate>
							::template solvable<Data[0]>;
					}
				}();

			};

		};

	};

}
