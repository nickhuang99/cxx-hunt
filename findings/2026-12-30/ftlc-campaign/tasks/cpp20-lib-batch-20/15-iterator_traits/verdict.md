# 15-iterator_traits — std::iterator_traits — `-std=c++20 -O0`

**判定：DIFF**（gcc=clang 但 ftlc 异 → 候选 bug；feature 本体三方一致，DIFF 在 C++20 边界探针）

- **feature**：`std::iterator_traits`（C++20：SFINAE 友好、pointer 缺省 void、用户可定义 iterator_concept）
- **page**：cppreference `cpp/iterator/iterator_traits`（/mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/iterator_traits.html）；规范/提案：P0896R4（ranges，C++20 的 iterator_concept）+ cppreference 语言页 `language/requires` [expr.prim.req]/4
- **为什么引入**：iterator_traits 是迭代器属性统一入口；C++20 让它对非迭代器 SFINAE 友好，缺 pointer 时给 void，并允许用户特化定义 iterator_concept。
- **用例**：`case.cpp`（正向：pointer 特化 / LegacyIter 缺 pointer -> void / 用户特化 iterator_concept / 容器迭代器 category；三方 cc=0 run=0 md5=4a0d482b93d57d50c97e2ad120b59666 一致）；`probe_requires_nondep.cpp`（非模板语境下 `requires { typename std::iterator_traits<NotIter>::value_type; }`）；`min_requires_nondep.cpp` / `min_requires_nondep_sizeof.cpp`（最小复现：`struct X {}; constexpr bool b = requires { typename X::nope; };`）。

## 实测（-std=c++20 -O0）

| 文件 | gcc 16.2.0 | clang 23.1.7 | ftlc 0.5.5 |
|---|---|---|---|
| case.cpp | cc=0 run=0 md5 4a0d…6666 | cc=0 run=0 md5 4a0d…6666 | cc=0 run=0 md5 4a0d…6666 |
| probe_requires_nondep.cpp | cc=1 (`'value_type' in 'struct std::iterator_traits<NotIter>' does not name a type`) | cc=1 (`no type named 'value_type'`) | **cc=0, run rc=0** |
| min_requires_nondep.cpp | cc=1 (`'nope' in 'struct X' does not name a type`) | cc=1 (`no type named 'nope' in 'X'`) | **cc=0, run rc=0 (b==false)** |
| min_requires_nondep_sizeof.cpp | cc=1 | cc=1 | **cc=0, run rc=0** |

完整输出见 `result.txt` 与 `probe_result.txt`。

## 依据

- cppreference `language/requires.html`（/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/requires.html）：
  「If a requires expression contains invalid types or expressions in its requirements, and it does not appear within the declaration of a templated entity, then the program is ill-formed.」
- ISO C++20 [expr.prim.req]/4 同文。
- 边界对照：模板/概念内（`template<class T> concept C = requires { typename T::nope; };`）三方一致 cc=0 且 C<X>==0；只有**非依赖**拼写分歧。
- `iterator_traits` 自身 SFINAE 友好性（`std::iterator_traits<NotIter>` 为空且默认构造）三方一致（case.cpp `sfinae=false`，`probe_result.txt`）。

## DIFF 证据链 2（common_iterator 约束）

- 最小复现：`min_common_iterator_same.cpp`（`using CI = std::common_iterator<int*, int*>;`）
- gcc/clang cc=1（约束不满足）；ftlc cc=0（构造时才报 ambiguous）
- 查重：`dedup-search-common-iterator.txt`（common_iterator 1 命中 #805 无关；constraint/is_same/sentinel_for 均 0 命中）
- issue 草稿：`issue-draft-common-iterator.md`

## DIFF 证据链 1（requires-expression 非依赖）

- 最小复现：`min_requires_nondep.cpp`、`min_requires_nondep_sizeof.cpp`（本目录）
- 期望：gcc/clang cc=1（ill-formed，[expr.prim.req]/4）；ftlc 实际 cc=0 run rc=0 输出 `0`
- GitHub 查重：`dedup-search.txt`（11 条查询，无匹配；最近 #1280 是 requires-clause on non-templated function，不同条款；#421 是 lazy template parsing 设计讨论）
- issue 草稿：`issue-draft.md`（HP 复核后才提）
- 环境：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; uname -sr: Linux 5.15.0-185-generic ; -std=c++20 -O0
