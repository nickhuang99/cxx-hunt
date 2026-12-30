# 17-less-void-n3421 — **Verdict: 支持（主用例） / DIFF（成员 typedef 探针，新候选 → issue-draft.md）**

**feature**：N3421 — std::less（透明特化 less<void>，N3421；cppreference less 例子 fun(1,2)/fun(1.0,1)/fun(1,2.0) 等 6 条 static_assert 全部采用） · **paper**：N3421（C++14）
- **规范/为什么引入**：/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/functional/less_void.html / less.html；N3421 为所有算术/位运算/比较/逻辑函数对象加入 `void` 透明特化（`is_transparent` + 转发参数推导返回类型），使异构比较/容器查找（N3657）可行；typed 主模板 `std::less<T>` 同属 [function.objects] 条款。

**用例 case.cpp**：typed `less<int>` 与透明 `less<void>`（含指针、用户类型、6 条 constexpr static_assert）：`is_transparent` 存在（void 特化）/不存在（typed）、两型不同、返回值与 constexpr 调用、异构参数。stdout（三方一致，md5 `60710087e33c3b5b255b8f0a0b301d06`）：`i=1 0|ptr=1 0|p=1 0`。

**三方实测**：gcc/clang/ftlc 全部 cc=0, run=0，md5 `60710087e33c3b5b255b8f0a0b301d06` 三方一致 → 主用例**支持**。

**探针 probe_member_typedefs.cpp**：typed `std::less<int>` 的成员 typedef first_argument_type / second_argument_type / result_type — gcc=clang `1 1 1`，ftlc `first_argument_type=0 second_argument_type=0 result_type=0`。C++14 里 typed 函数对象公开继承 `std::binary_function<T,T,T>`/`std::unary_function<T,T>`（cppreference Member types：*deprecated in C++17, removed in C++20*）→ ftlc 缺失这组 typedef 属 DIFF（新候选 issue-draft.md；gcc/clang 在 C++17/20 仍作扩展保留，ftlc 三个 std 均缺）。

**额外探针**：probe_ctad_less.cpp / min/probe_ctad_less.cpp：`std::less l;`（类模板实参推导，C++17 P0091R3）在 -std=c++14 被 ftlc 接受（cc=0）而 gcc=clang cc=1 → 与 cpp14-lib-batch-01 的 issue #1330（CTAD std::less l）相同，known #1330，不新报

**判定四态**：主用例 支持；成员 typedef 探针 DIFF（gcc=clang 接受，ftlc 拒绝），最小复现已落 min/，查重见 dedup-search.txt（0 命中）→ issue-draft.md。
**环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`，ftlc FTLC_NOCACHE=1（沙盒 /tmp/ftlc-b03-1634ge）。
