# 20-logical-and-void-n3421 — **Verdict: 支持（主用例） / DIFF（成员 typedef 探针，新候选 → issue-draft.md）**

**feature**：N3421 — std::logical_and（透明特化 logical_and<void>，N3421） · **paper**：N3421（C++14）
- **规范/为什么引入**：/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/functional/logical_and_void.html / logical_and.html；N3421 为所有算术/位运算/比较/逻辑函数对象加入 `void` 透明特化（`is_transparent` + 转发参数推导返回类型），使异构比较/容器查找（N3657）可行；typed 主模板 `std::logical_and<T>` 同属 [function.objects] 条款。

**用例 case.cpp**：typed `logical_and<int>` 与透明 `logical_and<void>`（含短路求值计数）：`is_transparent` 存在（void 特化）/不存在（typed）、两型不同、返回值与 constexpr 调用、异构参数。stdout（三方一致，md5 `ab180e36c2ef94f12cf0bda0b31c45ea`）：`i=1 0 0 0|mix=1 0|sc=0 1 hits=2`。

**三方实测**：gcc/clang/ftlc 全部 cc=0, run=0，md5 `ab180e36c2ef94f12cf0bda0b31c45ea` 三方一致 → 主用例**支持**。

**探针 probe_member_typedefs.cpp**：typed `std::logical_and<int>` 的成员 typedef first_argument_type / second_argument_type / result_type — gcc=clang `1 1 1`，ftlc `first_argument_type=0 second_argument_type=0 result_type=0`。C++14 里 typed 函数对象公开继承 `std::binary_function<T,T,T>`/`std::unary_function<T,T>`（cppreference Member types：*deprecated in C++17, removed in C++20*）→ ftlc 缺失这组 typedef 属 DIFF（新候选 issue-draft.md；gcc/clang 在 C++17/20 仍作扩展保留，ftlc 三个 std 均缺）。

**额外探针**：probe_typed_convert.cpp / min/probe_typed_convert.cpp：`std::logical_and<int>{}(0.5, 0.5)` — gcc=clang cc=0（typed=0 0），ftlc cc=0 但输出 typed=1 0（typed 版用原始 double 的 0.5 为真，未先转 int）→ 与 known #1554（typed logical functors evaluate original argument types）完全同一缺陷，known #1554，不新报

**判定四态**：主用例 支持；成员 typedef 探针 DIFF（gcc=clang 接受，ftlc 拒绝），最小复现已落 min/，查重见 dedup-search.txt（0 命中）→ issue-draft.md。
**环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`，ftlc FTLC_NOCACHE=1（沙盒 /tmp/ftlc-b03-1634ge）。
