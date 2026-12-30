# 10-p3379r0-expected-eq-constraints — 判定: DIFF

**特性**：P3379R0 Constraining std::expected equality operators（C++26）
**为什么引入**：约束 expected 的 == 运算符（requires 表达式 well-formed 且 convertible_to<bool>），使移动只/不可比较类型时不会误判 equality_comparable。
**规范 / 文档**：cppreference local: en/cpp/utility/expected/operator_cmp.html；ISO /mnt/sda3/diabloforum/cxx-2026-12-02/expected.object.eq.html。

## 实测（-std=c++26 -O0 三方；完整矩阵见 result.txt）
- **case.cpp**：`expected<int,int> x{1},y{2},e{unexpect,3}`；`x==y`/`x==1`/`e==unexpected(3)`/`equality_comparable<expected<NoEq,int>>`（NoEq 的 == deleted）。**gcc cc=0 输出 `0 1 1 0`（md5 6c78353520212687a6cdb7c7529b7c42）；ftlc cc=0 输出 `0 1 1 1`（md5 383a53881e883ff0ff2792a0f7bd1774）**，与 clang23+/usr/include/c++/11 相同（clang 输出 `0 1 1 1`）= 旧 header（libstdc++11 expected 无 P3379R0 约束）。
- **control clangctl(gcc16 headers)**：cc=0 输出 `0 1 1 0`（md5 6c7835…），**与 gcc 完全一致**；即 P3379R0 的『约束化』在 gcc16 headers 里实现了，ftlc 的内嵌 expected 未实现约束（equality_comparable 仍为 true）。
- **min/min.cpp**：`static_assert(!equality_comparable<expected<NoEq,int>>)` → gcc cc=0（通过），clangctl cc=0；**ftlc cc=1 `static assertion failed`**（= ftlc 不是 gcc=clang 拒，而是 ftlc 不符 P3379R0；连同 gcc=clangctl 接受 → DIFF）。
- **判定依据**：gcc 与 clang23+gcc16 headers 一致（接受了约束后的 expected），ftlc 行为不同 → **DIFF（gcc=clangctl 对，ftlc 错）**。

**判定：DIFF**
