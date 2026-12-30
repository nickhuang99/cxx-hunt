# 03-p2985r0-is_virtual_base_of — 判定: DIFF

**特性**：P2985R0 std::is_virtual_base_of（C++26）
**为什么引入**：类型特征：Base 是否为 Derived 的虚基类（忽略 cv）；配合继承层次反射/布局判定。
**规范 / 文档**：cppreference local: en/cpp/types/is_virtual_base_of.html；ISO /mnt/sda3/diabloforum/cxx-2026-12-02/meta.reflection.traits.html、version.syn.html。

## 实测（-std=c++26 -O0 三方；完整矩阵见 result.txt）
- **case.cpp**：`struct V{}; struct D: virtual V{}; struct N{}; struct E: N{}; struct A{}; struct B: A{};`；四个 static_assert + `is_virtual_base_of<V, const D>`。**gcc 16.2.0 cc=0 输出 `1 0 0 1`（md5 462bdaad625befc472367e81efa9a10f）**；clang23+gcc16 headers 同（clangctl cc=0 同 md5）。
- **ftlc 0.5.5 cc=1**：`error: use of undeclared identifier 'is_virtual_base_of_v'`（`is_virtual_base_of` 也缺，min/min.cpp 同）。ftlc prelude type_traits.hpp 无此 trait（grep 0 命中）。
- **FTM**：`__cpp_lib_is_virtual_base_of` ftlc 未定义、gcc 202406L（#701 家族）。
- **判定依据**：gcc 接受运行、ftlc 拒绝（缺 trait）→ DIFF 候选（查重 GitHub `is_virtual_base_of` total=0）。

**判定：DIFF**
