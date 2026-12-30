# 12-n3887-tuple_element_t — DIFF

**feature**：std::tuple_element_t · **paper**：N3887
- **规范/为什么引入**：N3887 增加别名模板 `std::tuple_element_t<I, T>`（`typename std::tuple_element<I,T>::type`，C++14）。cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/tuple/tuple_element.html`：`tuple_element` 只为 tuple/pair/array 等 tuple-like 类型特化，主模板无 `type`。
- **用例**：`case.cpp`：`tuple_element_t` 对 tuple(3 元素)、pair、const tuple、array、别名/模板参数位置、FTM。
- **三方实测**：gcc/clang/ftlc 全 cc=0, run=0，md5 `0090bf78dc4c4f653cd24659c4339387`（含 `ftm=201402L` 三方同）一致 → 正向支持。`y1`（const tuple）、`y2`（pair）三方一致。
- **探针（DIFF 所在）**：`min/min_tuple_element_string.cpp`：
  `using S = std::tuple_element_t<0, std::string>; sizeof(S)` —
  gcc=clang **cc=1**（`invalid use of incomplete type 'std::tuple_element<0, std::basic_string<char>>'` / `implicit instantiation of undefined template`），
  **ftlc cc=0，run=0，输出 `1`**（得到一个 1 字节 trivial 类型；`m1`/`m2`/`n1` 显示它不等于 char/string/void/nullptr_t）。
  同类：`tuple_element_t<0, int>`、`<0, void>`、`<0, int[3]>`、`<1,int>`、`<0, std::vector<int>>` 全部 ftlc 收（`f1`/`f2`/`f3`/`u3`/`v2`/`e1`/`e2`），gcc=clang 拒。
  重要对照：`std::tuple_element<0, std::string>::type`（不用别名）ftlc 正确拒绝（`k2`/`k3`/`m3` cc=1）——缺陷只在别名 `tuple_element_t` 路径。
  源码：`src/rt/prelude/type_traits.hpp:322-333`：`tuple_element` 主模板为空 + 带 `requires` 的局部特化，`tuple_element_t = typename tuple_element<I,T>::type`。
- **判定**：DIFF（gcc=clang 拒、ftlc 收且造出无意义的 1 字节类型）→ 候选 bug，见 `issue-draft.md`。
- **查重**：`dedup-search.txt`（`tuple_element_t string` 0、`tuple_element` 1 条无关 #1036、`tuples_by_type` 0）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`。
