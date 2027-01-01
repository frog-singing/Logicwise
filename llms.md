# logicwise 规则书

> 本文档为 `logicwise` 库的语法规约与能力矩阵，供 AI 编码助手及开发者速查。生成代码前必须严格核对本文档中的介词路由、可用性矩阵（仅限 `🟢`）及硬性约束，禁止凭猜测编造未声明的接口。

- C++ 标准: C++20
- 头文件: `#include <logicwise.h>` (本体功能), `#include <logicwise_devkit.h>` (验证自定义扩展组件)
- 命名空间: `using namespace logicwise::flatten_all;`

## 1. 词汇表

| 术语 | 说明 |
| :--- | :--- |
| index | 索引，不限定类型和阶数 |
| scalar index | 标量索引，一般所称之索引，类型为 `std::size_t` |
| extent | 范围 |
| arrangement | 排布 |
| elementwise | 逐元素（实体，不可打包） |
| pairwise | 逐对（归属 `multipletwise`） |
| tripletwise | 逐三元组（归属 `multipletwise`） |
| multipletwise | 逐多元组（实体，可打包） |
| bipartite | 二部（实体，仅 `(Type, Type)` 与 `(Value, Value)` 可打包） |
| multipartite | 多部（实体，可打包） |
| bipartite_with_padding | 带填充二部（虚拟，仅 `(Type, Type)` 与 `(Value, Value)` 可打包） |
| multipartite_with_padding | 带填充多部（虚拟，可打包） |
| material | 物料 |
| material domain | 物料论域：分为模板 (`template`) 与实例 (`instance`) |
| organization form | 组织形式：分为实体 (`concrete`) 与虚拟 (`virtual`) |
| material feeding | 物料给料：分为可打包 (`packable`) 与不可打包 (`non-packable`) |

## 2. 语法骨架与路由规则

- 所有表达式遵循统一链式结构（支持 `<...>`、`(...)` 及 `<...>(...)` 混合传参）：
`rangewise<QuantifierOrModeOption, Arrangement>::[<VirtualParameterInjection>[<...>][(...)].]Preposition[<Material>][(material)]`

- **虚拟组织形式参数注入**：当使用虚拟组织形式（`bipartite_with_padding`、`multipartite_with_padding`）时，需在 `rangewise` 子句之后、介词之前显式注入参数（如 `with_padding`、`with_packed_padding`）。

### 介词路由表

| 排布归属 | 必须配对的介词 | 组织形式 | 物料给料 |
| :--- | :--- | :--- | :--- |
| `elementwise` | `::in` | 实体 | 不可打包 |
| `multipletwise` | `::in` | 实体 | 可打包 |
| `bipartite` | `::between` | 实体 | 仅 `(Type, Type)` 与 `(Value, Value)` 可打包 |
| `multipartite` | `::among` / `::in_batch` | 实体 | 可打包 |
| `bipartite_with_padding` | `::between` | 虚拟，需注入 `with_padding` / `with_packed_padding` | 仅 `(Type, Type)` 与 `(Value, Value)` 可打包 |
| `multipartite_with_padding` | `::among` / `::in_batch` | 虚拟，需注入 `with_padding` / `with_packed_padding` | 可打包 |

## 3. 标准组件

- 以下标准组件均已导出至 `logicwise::flatten_all`（`typewise` 与 `valuewise` 保留为命名空间别名）。

### 3.1 Quantifier (`logicwise::quantifier`)
- `always_true` (⊤), `always_false` (⊥)
- `all_of` (∀), `any_of` (∃), `none_of` (¬∃), `not_every` (¬∀)
- `exactly` (=), `at_least` (≥), `at_most` (≤), `more_than` (>), `less_than` (<)

### 3.2 Mode Option (`logicwise::mode`)
- **Traversal**: `for_each`, `in_reverse_for_each`
- **Query**: `query`
- **View**: `view`, `in_reverse_view`

### 3.3 Arrangement (`logicwise::arrangement`)

#### Elementwise

| 原语 | 注释 |
| :--- | :--- |
| `element` | 单个元素 |
| `palindrome_element` | 回文序列元素 |

#### Pairwise

| 原语 | 注释 |
| :--- | :--- |
| `permutation_pair` | 排列对 |
| `combination_pair` | 组合对 |
| `cartesian_power_pair` | 笛卡尔幂对 |
| `multichoose_pair` | 多重组合对 |
| `linear_adjacent_pair` | 单向线性相邻对 |
| `circular_adjacent_pair` | 单向环状相邻对 |

#### Tripletwise

| 原语 | 注释 |
| :--- | :--- |
| `permutation_triplet` | 排列三元组 |
| `combination_triplet` | 组合三元组 |
| `cartesian_power_triplet` | 笛卡尔幂三元组 |
| `multichoose_triplet` | 多重组合三元组 |
| `linear_adjacent_triplet` | 单向线性相邻三元组 |
| `circular_adjacent_triplet` | 单向环状相邻三元组 |

#### Multipletwise *(需明确元数: `XXX_multiplet<Arity>`)*

| 原语 | 注释 |
| :--- | :--- |
| `permutation_multiplet` | 排列多元组 |
| `combination_multiplet` | 组合多元组 |
| `cartesian_power_multiplet` | 笛卡尔幂多元组 |
| `multichoose_multiplet` | 多重组合多元组 |
| `linear_adjacent_multiplet` | 单向线性相邻多元组 |
| `circular_adjacent_multiplet` | 单向环状相邻多元组 |

#### Bipartite

| 原语 | 注释 |
| :--- | :--- |
| `cartesian_product_pair` | 笛卡尔积对 |
| `zip_pair_truncation` | 截断对齐对 |
| `zip_pair_matching` | 匹配对齐对 |
| `zip_pair_padding` | 填充对齐对（虚拟，需注入填充参数） |

#### Multipartite

| 原语 | 注释 |
| :--- | :--- |
| `cartesian_product_tuple` | 笛卡尔积多元组 |
| `zip_tuple_truncation` | 截断对齐多元组 |
| `zip_tuple_matching` | 匹配对齐多元组 |
| `zip_tuple_padding` | 填充对齐多元组（虚拟，需注入填充参数） |

#### Algebra

| 原语 | 注释 |
| :--- | :--- |
| `reverse_arrangement` | 反转排布，提供 `-arrangement` 重载 |
| `compose_arrangement` | 复合排布，提供 `left_arrangement | right_arrangement` 重载 |

- 复合排布支持的组合为 `any_arrangement | elementwise_arrangement` 和 `elementwise_arrangement | multipletwise_arrangement`。
  若右侧排布为通过 `view.to_arrangement()` 冻结的 `view_arrangement`，左侧排布的输出长度必须满足右侧排布的 `valid_extent` 范围要求（`>=` 右侧期望输入范围）。

### 3.4 Wrapper (`logicwise::wrapper` / `logicwise::typewise` / `logicwise::valuewise`)
- **元素与列表**：`type_element`, `value_element`, `type_value_pair`；`type_list`, `as_type_list`, `value_list`, `as_value_list`（Concept: `typewise::List`, `valuewise::List`）。
- **包装器 (`wrapper`) 与包装器实例 (`wrapper instance`)**：直接接收元素参数包的一阶模板（如 `type_list`、`value_list`、`type_<name>`、`archetype<Relation>::of` / `::wrapping`，可传入 `bake<Wrapper>`）称为 `wrapper`；实例化后的容器类型称为 `wrapper instance`。
- **关系原型 (`relational archetype`) 与关系结构 (`relational structure`)**：`tolerance_class`, `equivalence_class`, `tolerance_set`, `set`, `poset`, `chain`, `antichain`
  - **结构与约束**：模板 `typewise::<name><[Relation]>` / `valuewise::<name><[Relation]>` 为关系原型，绑定关系后的特化（`archetype<Relation>` 或默认 `archetype<>`）为关系结构；提供默认一阶包装器别名 `type_<name>` / `value_<name>`（如 `type_set<Ts...> = typewise::set<>::of<Ts...>`），以及首字母大写外延约束 `typewise::<Name><Range, [Relation]>` / `valuewise::<Name><Range, [Relation]>`。
  - **成员契约**：
    - `::of<...>`（严格构造 `wrapper`）：带 `requires` 性质见证检查（`archetype<Relation>` 用 `Relation` 校验；`archetype<>` 用默认关系校验）。
    - `::wrapping<...>`（信任构造 `wrapper`）：跳过校验 O(1) 构造（`archetype<Relation>` 绑定 `Relation`；`archetype<>` 绑定默认关系）。
    - `::proven<Range>`（已证明判别）：编译期 `bool` 常量，`archetype<Relation>::proven` 要求关系精确匹配 `Relation`；`archetype<>::proven` 信任任意既有合法关系。
  - **证明双轨机制（以 `Set` 为例）**：已包装的 `wrapper instance` 走 **O(1) 快路径信任**；未包装的普通列表亦可传入 `Set`，但会触发 **O(N²) 现场见证扫描**。
- **转换工具** *(第二参数传入 `relational structure`，如 `typewise::set<>` 或 `typewise::set<Relation>`)*：
  - `regard_as<Range, RelationalStructure>`：已满足 `RelationalStructure::proven<Range>` 则原样透传，否则调用 `RelationalStructure::of` 验证构造。
  - `cast_into<Range, RelationalStructure>`：跳过验证，直接调用 `RelationalStructure::wrapping` 强制重包装。

### 3.5 Relation (`logicwise::relation` / `logicwise::typewise` / `logicwise::valuewise`)
- **同质关系 (`homogeneous_relation`)**：
  - **关系分类**：`tolerance`、`equivalence`、`partial_order`
  - **关系公理谓词 (`property`)** *(均接收 `auto Relation` 及可选 `auto PresetEquivalenceRelation = default_equivalence_relation`，需配合 `all_of` 与对应最优复杂度排布使用)*：
    - 搭配 `element`：`reflexivity<Relation>`（自反性）、`irreflexivity<Relation>`（反自反性）
    - 搭配 `combination_pair`：`symmetry<Relation>`（对称性）
    - 搭配 `permutation_pair`：`coreflexivity<Relation, [PresetEquivalenceRelation]>`（共自反性）
    - 搭配 `multichoose_pair`：`antisymmetry<Relation, [PresetEquivalenceRelation]>`（反对称性）、`asymmetry<Relation>`（非对称性）、`connectedness<Relation>`（连通性）、`trichotomy<Relation, [PresetEquivalenceRelation]>`（三分性）
    - 搭配 `cartesian_power_triplet`：`transitivity<Relation>`（传递性）、`euclidean<Relation>`（欧几里得性）
  - **关系转换器**：`symmetric_kernel<Relation>`（提取对称核 `Relation(a, b) && Relation(b, a)`）
- **包含与互斥 Concept**：
  - **元素归属**：`BelongsTo<Element, Range, [SameAs]>`, `UniqueIn<Element, Range, [SameAs]>`, `UnrepeatedIn<Element, Range, [SameAs]>`
  - **范围与子集包含**：`SubRangeOf<SubRange, SuperRange, [SameAs]>`, `UniquelyContainedIn<Target, Source, [SameAs]>`, `UnrepeatedlyContainedIn<Target, Source, [SameAs]>`, `SubSetOfRange<SubSetRange, SuperRange, [SameAs]>`, `RepresentativeSetOf<RepresentativeRange, SuperRange, [SameAs]>`, `SubSetOf<SubSet, SuperSet, [SameAs]>`, `SubSetoidOf<SubSetoid, SuperSetoid>`, `ProperSubSetOf<SubSet, SuperSet, [SameAs]>`, `ProperSubSetoidOf<SubSetoid, SuperSetoid>`
  - **等价判别**：`SameRangeAs<RangeA, RangeB, [SameAs]>`, `SameSetAs<SetA, SetB, [SameAs]>`, `SameSetoidAs<SetoidA, SetoidB>`
  - **互斥判别**：`DisjointRangeFrom<RangeA, RangeB, [SameAs]>`, `DisjointSetFrom<SetA, SetB, [SameAs]>`
  - **前置约束**：`*Range*` 允许含重复项；`SubSetOf` / `ProperSubSetOf` 要求双方满足 `Set` 约束；所有 `*Setoid*` 要求双方为已证明的 `set` 实例且携带相同 `equivalence_relation`，不接收额外 `SameAs`。

### 3.6 Toolbox (`logicwise::toolbox`)
- `type_extractor<Value...>`, `decl_type<Value>`（从非类型模板参数提取类型）
- `to_value_list<Container, ValueList = value_list>`（将编译期 `VectorLike` 或 `TupleLike` 容器转为 `ValueList`）
- `to_variant_array`（将 `TupleLike` 实例或 `valuewise::List` 转为运行期 `std::array<std::variant<...>, N>`）
- `iota<Start, End, ValueWrapper = value_list>`（左闭右开区间 `[Start, End)` 值序列）、`scalar_index_sequence<Count, ValueWrapper = value_list>`（`[0, Count)` 标量索引序列）

## 4. 模式接口清单

**通用派生规则 (`rangewise_*` 变体)**：
- 针对**同质 template material**，凡接收 `verifier`、`operation`、`combinator`、`predicate`、`*_relation`、`mapping` 等 lambda 参数的方法，均额外提供对应的 `rangewise_*` 版本（如 `rangewise_satisfies`、`rangewise_execute`、`rangewise_fold`、`rangewise_select`、`rangewise_remove`、`rangewise_sort`、`rangewise_forge_into_value`、`rangewise_forge_into_instance` 等）。
- 在 `rangewise_*` 版本中，原本展开传递给 lambda 的元素参数包会被封装为 `View`（单目回调接收 `[] <auto View>`，双目关系回调接收 `[] <auto View1, auto View2>`）。
- 接收 alias 的方法同样提供对应的 `rangewise_fold`、`rangewise_fold_with_index`、`rangewise_forge_into_type` 版本，需传入能处理 `View` 的模板别名（如 `template<auto View> using Alias = ...;`）。

**类型语义返回值规范**：
- 当返回值的语义是类型时，如果该类型的语义是 `wrapper instance` 或 `arrangement`、`view` 等 `logicwise` 内部无状态类型，那么直接返回该类型的实例。如果该类型可能是任意类型（存在不可构造风险），那么提供方需要使用 `std::type_identity<TargetType>{}` 或同类包装器包装，接收方需要通过 `typename decltype(return_value)::type` 取用。

### 4.1 Verification Mode
- **executor**: `satisfies(verifier)`（提供 trait 接口）

### 4.2 Traversal Mode
- **executor**: `execute(operation)`, `execute_until(operation)`, `execute_while(operation)`
- **executor with index**: `execute_with_index(operation)`, `execute_until_with_index(operation)`, `execute_while_with_index(operation)`
- **fold**:
  - `fold<typename Accumulator>(to_type_combinator)`（提供 alias 接口）
  - `fold<auto Accumulator>(to_value_combinator)`
  - `fold(accumulator, to_instance_combinator)`
  - `fold_with_index<typename Accumulator>(to_type_combinator)`（提供 alias 接口）
  - `fold_with_index<auto Accumulator>(to_value_combinator)`
  - `fold_with_index(accumulator, to_instance_combinator)`

### 4.3 Query Mode

> 所有 predicate 提供 trait 接口。排布满足可打包物料给料时，对象检索方法返回 view。

- **meta data**: `empty()`, `operator bool()`, `size()`
- **executor**: `count(predicate)`, `find_first(predicate)`, `find_last(predicate)`, `get<ScalarIndex>()`, `[scalar_index]`, `at<ScalarIndex>()`, `at(scalar_index)`
- **executor with index**: `find_first_index(predicate)`, `find_last_index(predicate)`, `index_at<ScalarIndex>()`, `index_at(scalar_index)`, `lookup<Index>()`, `lookup(index)`, `try_lookup<Index>()`, `try_lookup(index)`

### 4.4 View Mode

> 计算模型：采用**急切求值、惰性物化**策略——每次 `adaptor` 调用均立即折叠为扁平轻量的静态索引映射，仅在 `bake`、`forge` 等终结操作时物化容器实例，连续多步链式调用无须担心类型符号长度膨胀或递归深度溢出。

- **meta data**: `empty()`, `operator bool()`, `size()`
- **adaptor** *(其中的 predicate 和 二元关系 提供 trait 接口)*:
  - `reverse`, `take<Count>`, `drop<Count>`, `take_last<Count>`, `drop_last<Count>`, `slice<Start, End>`
  - `take_while(predicate)`, `take_until(predicate)`, `drop_while(predicate)`, `drop_until(predicate)`, `take_last_while(predicate)`, `take_last_until(predicate)`, `drop_last_while(predicate)`, `drop_last_until(predicate)`
  - `select(predicate)`, `remove(predicate)`
  - `unique_first(equivalence_relation)`, `unique_last(equivalence_relation)`, `unique_adjacent_first(equivalence_relation)`, `unique_adjacent_last(equivalence_relation)`
  - `sort(strict_weak_order)`
  - `sort_with_partial_weak_order(partial_weak_order)`, `unique_first_with_partial_weak_order(partial_weak_order)`, `unique_last_with_partial_weak_order(partial_weak_order)`
  - `sort_topologically(acyclic_relation)`
  - `sort_topologically_with_partial_partial_order(partial_partial_order)`（`partial_partial_order` 指部分偏序关系，不是笔误）
- **adaptor with index**: `select_with_index(predicate)`, `remove_with_index(predicate)`
- **multipletwise adaptor**: `rearrange_each(arranger)`, `rearrange_each_into<Arrangement>()`, `rearrange_each_into(arrangement)`
- **materializer**:
  - `bake<Wrapper = type_list/value_list>`（单层视图指定外层包装器；双层嵌套视图时为 `bake<InnerWrapper = type_list/value_list, OuterWrapper = type_list>`，先内后外）
  - `bake_for_decltype`（语义同 `bake`，在 `wrapper instance` 不可构造时使用）
  - `forge_into_type<TypeWrapper>(mapping)`（提供 alias 接口）
  - `forge_into_value<ValueWrapper>(mapping)`
  - `forge_into_instance(mapping)`
- **shifter**:
  - `to_arrangement()`, `to_verification<Quantifier>()`, `to_verification(quantifier)`, `to_traversal()`, `to_query()`
  - `devirtualize()`（基空间实体化，虚拟视图可用）

## 5. Logicwise Roadmap

- roadmap 矩阵未涉及的组件默认可用。矩阵中未列出的组合（如 Instance × View）视为不支持。
- 仅允许调用标记为 `🟢` 的已实现功能组合，严禁调用其他状态组合。

### Legend

| 🟢 done | 🟡 in progress | 🔵 refactoring | 🔴 upcoming | ⚪ todo |
| --- | --- | --- | --- | --- |

### Mode × Arrangement : Template

| Mode | Elementwise | Multipletwise | Multipartite | Multipartite with Padding |
| :--- | :---: | :---: | :---: | :---: |
| **Verification** | 🟢 | 🟢 | 🟢 | 🟢 |
| **Traversal** | 🟢 | 🟢 | 🟢 | 🟢 |
| **Query** | 🟢 | 🟢 | 🟢 | 🟢 |
| **View** | 🟢 | 🟢 | 🟢 | 🟢 |

### Mode × Arrangement : Template View

| Mode | Elementwise | Multipletwise |
| :--- | :---: | :---: |
| **Verification** | 🟡 | 🟡 |
| **Traversal** | 🟡 | 🟡 |
| **Query** | 🟡 | 🟡 |
| **View** | 🟡 | 🟡 |

### Mode × Arrangement : Instance

| Mode | Elementwise | Multipletwise | Multipartite | Multipartite with Padding |
| :--- | :---: | :---: | :---: | :---: |
| **Verification** | 🟢 | 🔴 | ⚪ | ⚪ |
| **Traversal** | 🔵 | 🔴 | ⚪ | ⚪ |
| **Query** | 🔵 | ⚪ | ⚪ | ⚪ |

### Mode × Arrangement : Bipartite

| Mode | (Type, Type) | (Value, Value) | (Type, Value) | (Value, Type) | (instance, instance) | (Type, instance) | (Value, instance) |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| **Verification** | 🟢 | 🟢 | 🟢 | 🟢 | 🟢 | 🟢 | 🟢 |
| **Traversal** | 🟢 | 🟢 | 🔵 | 🔵 | 🔵 | 🔵 | 🔵 |
| **Query** | 🟢 | 🟢 | ⚪ | ⚪ | ⚪ | ⚪ | ⚪ |
| **View** | 🟢 | 🟢 | ⚪ | ⚪ | / | / | / |

### Mode × Arrangement : Bipartite with Padding

| Mode | (Type, Type) | (Value, Value) | (Type, Value) | (Value, Type) | (instance, instance) | (Type, instance) | (Value, instance) |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| **Verification** | 🟢 | 🟢 | 🟢 | 🟢 | 🟢 | 🟢 | 🟢 |
| **Traversal** | 🟢 | 🟢 | 🔵 | 🔵 | 🔵 | 🔵 | 🔵 |
| **Query** | 🟢 | 🟢 | ⚪ | ⚪ | ⚪ | ⚪ | ⚪ |
| **View** | 🟢 | 🟢 | ⚪ | ⚪ | / | / | / |

## 6. 硬性约束与边界规则

1. **Lambda 捕获禁令**：
   - `traversal` 模式下 `fold` 与 `fold_with_index` 的 `combinator` 不可捕获。
   - `query` 模式下当物料为 `type` 和 `value` 时，`find_first` / `find_last` 的 `predicate` 不可捕获。
   - `view` 模式下所有 lambda 一律不可捕获，`forge_into_instance` 的 `mapping` 是唯一例外。
   - 其余场景的 lambda 均允许捕获。
2. **虚拟组织形式限制**：虚拟组织形式（如 padding 模式）不支持含 `index` 的方法；需先调用 `devirtualize()` 进行基空间实体化。
3. **排布复用**：`view` 调用 `.to_arrangement()` 生成无状态排布类型后，可直接作为 `Arrangement` 传入后续 `rangewise` 表达式，跨同长度序列复用。
4. **多路纯同质限制**：`::among`（`multipartite` / `multipartite_with_padding`）仅接受纯 `type_list` 包或纯 `value_list` 包，严禁混搭；类型与值混搭请使用两路的 `::between`（`bipartite` / `bipartite_with_padding`）。
5. **冻结排布的路由与范围兼容规则**：通过 `.to_arrangement()` 冻结的排布保留原路由归属（如 `::in` 冻结仅可用于 `::in`，`::among` 冻结仅可用于 `::among`）。复用到新物料时，实体排布要求新物料各维长度 **大于等于（`>=`）** 冻结时的范围（`Extent`）；带填充排布要求最大维度 **`>=`** 冻结最大值，其余非最大维度必须 **严格等于（`==`）** 冻结时的长度。

## 7. 标准代码范例

### 7.1 视图变换、排布冻结 (`to_arrangement`) 与跨物料域复用
```cpp
using namespace logicwise::flatten_all;

template<int V> struct Item { static constexpr int val{ V }; };
template<typename... Ts> struct CustomPack {
	template<typename NewT> using append = CustomPack<Ts..., NewT>;
};

// 1. 筛选、排序并冻结为无状态排布 (原序列索引映射为:[2, 3, 0])
using arranged_element = decltype(
	rangewise<view, element>
	::in<type_list<Item<3>, void, Item<1>, Item<2>>>()
	.remove<std::is_void>()
	.sort([] <typename A, typename B> { return A::val < B::val; })
	.to_arrangement()
);

// 2. 跨编译期值列表与运行期容器复用同一排布
using reused_on_values = decltype(
	rangewise<view, arranged_element>
	::in<value_list<10, 20, 30, 40>>()
	.forge_into_type<CustomPack>([] <auto V> { return std::type_identity<Item<V>>{}; })
);
static_assert(std::same_as<reused_on_values, CustomPack<Item<30>, Item<40>, Item<10>>>);

int count{ 0 };
rangewise<in_reverse_for_each, arranged_element>
	::in(std::vector{ 10, 20, 30, 40 })
	.execute([&] (int v) { std::cout << v << " "; count += v; }); // 输出: 10 40 30
std::cout << count << "\n\n"; // 输出: 80
```

### 7.2 排布代数 (`|`)、子视图派生 (`rangewise_*`) 与双层 `bake`
```cpp
using namespace logicwise::flatten_all;

// 管道复合排布 + rangewise_* 回调接收子视图 View (NTTP)
using composed_pair = decltype(
	rangewise<view, decltype(arranged_element{} | combination_pair{})>
	::in<type_list<Item<3>, void, Item<1>, Item<2>>>()
	.rangewise_select([] <auto View> {
		return rangewise<all_of, element>
			::in<decltype(View.bake())>()
			.satisfies([] <typename T> { return T::val >= 2; });
	})
	.rangewise_sort([] <auto V1, auto V2> {
		return V1.forge_into_instance([] <typename T> { return T::val; })
			 < V2.forge_into_instance([] <typename T> { return T::val; });
	})
	.to_arrangement()
);

// 双层视图 bake<InnerWrapper, OuterWrapper> 先指定内层，外层按默认填充 type_list
using verified_pairs = decltype(
	rangewise<view, composed_pair>
	::in<type_list<Item<3>, void, Item<1>, Item<2>>>()
	.bake<CustomPack>()
);
static_assert(std::same_as<verified_pairs, type_list<CustomPack<Item<2>, Item<3>>>>);
```

### 7.3 编译期折叠 (`fold`)、惰性视图叠加与多部类型映射 (`forge_into_type`)
```cpp
using namespace logicwise::flatten_all;

// 1. 类型折叠：回调返回 std::type_identity<Next>{}，外层通过 ::type 提取
using folded_pack = typename decltype(
	rangewise<for_each, element>
	::in<type_list<int, double, char>>()
	.fold<CustomPack<>>([] <typename Acc, typename T> {
		return std::type_identity<typename Acc::template append<T*>>{};
	})
)::type;
static_assert(std::same_as<folded_pack, CustomPack<int*, double*, char*>>);

// 2. 惰性视图连续叠加（NTTP 传递 View），最后一次性 bake 实体化
using lazy_filtered = decltype(
	rangewise<for_each, element>
	::in<type_list<void, char>>()
	.fold<rangewise<view, element>::in<CustomPack<int, void, double, char>>()>(
		[] <auto View, typename Bad> {
			return View.remove([] <typename T> { return std::same_as<T, Bad>; });
		}
	)
	.bake<CustomPack>()
);
static_assert(std::same_as<lazy_filtered, CustomPack<int, double>>);

// 3. 多部笛卡尔积展开并映射为自定义变参模板
using product_pack = decltype(
	rangewise<view, cartesian_product_tuple>
	::among<type_list<Item<1>, Item<2>>, type_list<Item<3>, Item<4>>>()
	.forge_into_type<CustomPack>([] <typename A, typename B> {
		return std::type_identity<Item<A::val + B::val>>{};
	})
);
static_assert(std::same_as<product_pack, CustomPack<Item<4>, Item<5>, Item<5>, Item<6>>>);
```

### 7.4 跨物料域 `bipartite` 验证与虚拟组织形式参数注入 (`with_padding`)
```cpp
using namespace logicwise::flatten_all;

constexpr std::array runtime_arr{ 10, 20, 30 };

// 1. 截断对齐验证（混合编译期 TypeList 与运行期数组）
static_assert(
	rangewise<all_of, zip_pair_truncation>
	::between<type_list<Item<10>, Item<20>>>(runtime_arr)
	.satisfies([] <typename T>(int v) { return T::val == v; })
);

// 2. 虚拟排布：with_padding<PadType>(pad_val) 紧跟 rangewise 后，随后用 .between(...)
static_assert(
	rangewise<all_of, zip_pair_padding>
	::with_padding<Item<30>>(0)
	.between<type_list<Item<10>, Item<20>>>(runtime_arr)
	.satisfies([] <typename T>(int v) { return T::val == v; })
);
```

### 7.5 查询模式 (`query`) 与关系结构 (`proven` / `wrapping` / `of`)
```cpp
using namespace logicwise::flatten_all;

using Items = type_list<Item<1>, Item<2>, Item<1>, Item<3>>;
inline constexpr auto same_val = [] <typename A, typename B> { return A::val == B::val; };

// 1. Query 模式检索索引与元素
static constexpr std::size_t idx = rangewise<query, element>
	::in<Items>()
	.find_first_index([] <typename T> { return T::val == 2; })
	.value();
static_assert(idx == 1);

using Found = typename decltype(rangewise<query, element>::in<Items>().lookup<idx>())::type;
static_assert(std::same_as<Found, Item<2>>);

// 2. 通过 bake<structure::wrapping> 将已去重视图物化为关系结构实例
using UniqueSet = decltype(
	rangewise<view, element>
	::in<Items>()
	.unique_first(same_val)
	.bake<typewise::set<same_val>::wrapping>()
);
static_assert(typewise::set<same_val>::proven<UniqueSet>);
static_assert(UniqueSet::size == 3);

// 3. 直接以 structure::of<...> 严格构造的关系结构实例作为 ::in<...> 的输入物料
static_assert(
	rangewise<all_of, element>
	::in<typewise::set<same_val>::of<Item<10>, Item<20>, Item<30>>>()
	.satisfies([] <typename T> { return T::val % 10 == 0; })
);
```

### 7.6 有向无环图拓扑排序 (`sort_topologically`) 与关系公理校验 (`property`)
```cpp
using namespace logicwise::flatten_all;

struct Core {};
struct Network {};
struct Gameplay {};

// 依赖关系：Core 必须在 Network 之前，Network 必须在 Gameplay 之前（若存在环则触发编译期诊断）
inline constexpr auto dep_order = [] <typename Before, typename After> {
	return (std::same_as<Before, Core> && std::same_as<After, Network>) ||
	       (std::same_as<Before, Network> && std::same_as<After, Gameplay>);
};

// 1. 编译期校验依赖关系满足非对称性（搭配 multichoose_pair）
using Modules = type_list<Gameplay, Core, Network>;
static_assert(rangewise<all_of, multichoose_pair>::in<Modules>().satisfies(typewise::asymmetry<dep_order>));

// 2. 自动排出安全初始化顺序
using InitOrder = decltype(
	rangewise<view, element>
	::in<Modules>()
	.sort_topologically(dep_order)
	.bake<CustomPack>()
);
static_assert(std::same_as<InitOrder, CustomPack<Core, Network, Gameplay>>);
```

### 7.7 集合包含/互斥 Concept、自定义等价关系与 `Setoid` 内涵等价
```cpp
using namespace logicwise::flatten_all;

using AllowedItems = type_list<Item<1>, Item<2>, Item<3>, Item<4>>;
using GroupA = type_list<Item<1>, Item<2>, Item<1>>; // 含重复项的普通列表 (Range)
using GroupB = type_list<Item<3>, Item<4>>;

// 1. 约束普通列表（Range）：默认等价关系下的归属、子范围包含与零交集互斥
template<typename T>
	requires typewise::BelongsTo<T, AllowedItems>
constexpr int extract_allowed_value() { return T::val; }

static_assert(extract_allowed_value<Item<2>>() == 2);
static_assert(typewise::SubRangeOf<GroupA, AllowedItems>);
static_assert(typewise::DisjointRangeFrom<GroupA, GroupB>);

// 2. 自定义等价关系（SameAs 商集划分）与 Setoid 内涵等价
inline constexpr auto same_mod10 = [] <typename A, typename B> { return (A::val % 10) == (B::val % 10); };
using BaseModList  = type_list<Item<1>, Item<2>, Item<3>>;
using QueryModList = type_list<Item<11>, Item<22>, Item<31>>;

static_assert(typewise::BelongsTo<Item<11>, BaseModList, same_mod10>);
static_assert(typewise::SubRangeOf<QueryModList, BaseModList, same_mod10>);

using ModSetA = typewise::set<same_mod10>::of<Item<1>, Item<12>, Item<23>>;
using ModSetB = typewise::set<same_mod10>::of<Item<33>, Item<2>, Item<11>>;
static_assert(typewise::SameSetAs<ModSetA, ModSetB, same_mod10>); // 外延等价（显式指定关系）
static_assert(typewise::SameSetoidAs<ModSetA, ModSetB>);            // 内涵等价（自动校验携带关系一致）

// 3. 自定义属性集合构造与 proven 校验
inline constexpr auto same_size = [] <typename A, typename B> { return sizeof(A) == sizeof(B); };
using DistinctSizeSet = typewise::set<same_size>::of<char, int, double>;
static_assert(typewise::set<same_size>::proven<DistinctSizeSet>);
static_assert(typewise::SubSetOf<typewise::set<same_size>::of<char, double>, DistinctSizeSet, same_size>);
```

### 7.8 行内重排 (`rearrange_each` / `rearrange_each_into`) 与批量入口 (`in_batch`)
```cpp
using namespace logicwise::flatten_all;

// 1. rearrange_each 按局部性质定序；rearrange_each_into 直接应用已有排布
using reordered_pairs = decltype(
	rangewise<view, combination_multiplet<2>>
	::in<type_list<Item<3>, Item<1>, Item<2>>>()
	.rearrange_each([] <auto LocalView> {
		return LocalView.sort([] <typename A, typename B> {
			return A::val < B::val;
		}).to_arrangement();
	})
	.rearrange_each_into(-element{}) // 亦支持模板形式 .rearrange_each_into<reverse_arrangement<element>>()
	.bake<CustomPack>()
);
static_assert(std::same_as<
	reordered_pairs,
	type_list<
		CustomPack<Item<3>, Item<1>>,
		CustomPack<Item<3>, Item<2>>,
		CustomPack<Item<2>, Item<1>>
	>
>);

// 2. in_batch 直接接收列表的列表（如配合 zip_tuple_matching 实现 2×3 → 3×2 转置）
using matrix = type_list<
	type_list<Item<1>, Item<2>, Item<3>>,
	type_list<Item<4>, Item<5>, Item<6>>
>;
using transposed = decltype(
	rangewise<view, zip_tuple_matching>
	::in_batch<matrix>()
	.bake<CustomPack>()
);
static_assert(std::same_as<
	transposed,
	type_list<
		CustomPack<Item<1>, Item<4>>,
		CustomPack<Item<2>, Item<5>>,
		CustomPack<Item<3>, Item<6>>
	>
>);
```
