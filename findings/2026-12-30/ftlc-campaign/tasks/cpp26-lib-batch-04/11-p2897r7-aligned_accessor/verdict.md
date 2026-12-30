# 11-p2897r7-aligned_accessor — 判定: DIFF

**特性**：P2897R7 std::aligned_accessor（C++26）
**为什么引入**：mdspan accessor 表达指针 over-alignment（byte_alignment），配合 assume_aligned。
**规范 / 文档**：cppreference local: en/cpp/container/mdspan.html（aligned_accessor (C++26)）；ISO /mnt/sda3/diabloforum/cxx-2026-12-02/mdspan.syn.html、views.multidim.html。

## 实测（-std=c++26 -O0 三方；完整矩阵见 result.txt）
- **case.cpp**：`using A = std::aligned_accessor<int,64>`、`byte_alignment==64`、`mdspan<int,dims<1>,layout_right,A>`。**gcc cc=0 run 输出 `3 64 1`（md5 b8a9a3b25540ea59266167fecc19de86）**；clangctl(gcc16 headers) cc=0 同 md5（clang23+/usr/include/c++/11 无 mdspan 文件，cc=1）。
- **ftlc cc=1**：`error: 'std::aligned_accessor' does not name a type`（min: `use of undeclared identifier 'aligned_accessor'`）；ftlc prelude 无 aligned_accessor。
- **FTM**：`__cpp_lib_aligned_accessor` ftlc 未定义、gcc 202411L（#701 家族）。
- **判定依据**：gcc(=clangctl) 接受运行、ftlc 拒绝 → DIFF 候选（查重 `aligned_accessor` total=0）。

**判定：DIFF**
