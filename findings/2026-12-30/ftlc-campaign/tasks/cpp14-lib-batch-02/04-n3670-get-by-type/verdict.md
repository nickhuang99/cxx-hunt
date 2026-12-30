# 04-n3670-get-by-type — DIFF

**feature**：Addressing tuples by type: std::get<T>() · **paper**：N3670
- **规范/为什么引入**：cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/tuple/get.html`（5-8）— `template<class T, class... Types> constexpr T& get(tuple<Types...>&)` 等 4 个重载 (since C++14)；「Fails to compile unless the tuple has exactly one element of that type」。FTM `__cpp_lib_tuples_by_type` 201304L。
- **用例**：`case.cpp`：tuple 按类型取值（可写引用 `std::get<int>(t)=7`、`get<T>` 类型 `int&`）、pair 的 get<string>/get<int>、const lvalue 返回 `const T&`、`tuple<int, const int, double, double>`（cppreference 例子：`get<int>` 与 `get<const int>` 各自唯一）、rvalue 把 string 成员 move 出来、`get<1>` 索引形式回归。输出 `t0=7 t_byT=7 tdbl=2.5 ... pulled=moved-payload mvempty=1`。
- **三方实测**：gcc/clang/ftlc 全 cc=0, run=0，md5 `963df75aae0d1b3701b48fceca57e26f` 一致；FTM `__cpp_lib_tuples_by_type=201304L` 三方一致。
- **负例（直接调用，三方都拒）**：`ab`（`tuple<int,int>` 上 `get<int>`）、`p4e`（`tuple<int,string>` 上 `get<double>`）、`p4g`（`get<const double>`）、`s1`（索引越界）→ gcc=clang=ftlc cc=1。
- **探针（DIFF 所在）**：`min/min_get_sfinae.cpp` — 在 SFINAE（`void_t<decltype(std::get<double>(declval<T&>()))>`）中探测 `get<double>`：
  gcc=clang **cc=0 输出 `one=1 dup=1 none=1`**；ftlc **cc=0 输出 `one=1 dup=0 none=0`**。
  即 libstdc++ 把「T 出现次数 != 1」放在函数体内的 static_assert，SFINAE 探测时表达式仍良构；ftlc 的 `get<T>` 签名带 `enable_if_t<__ftl_tup_one<T,Ts...>>`（源码 `src/rt/prelude/array_optional.hpp:881-886`），SFINAE 直接失败。行为差异真实可观测（gcc=clang ≠ ftlc）→ 判 **DIFF**，但注意方向：ftlc 更 SFINAE-friendly，标准 C++14 未规定 SFINAE 与否（cppreference 只说 "Fails to compile"），是否算缺陷交 HP 裁定；`issue-draft.md` 按 interop/compat 候选记录。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`。
