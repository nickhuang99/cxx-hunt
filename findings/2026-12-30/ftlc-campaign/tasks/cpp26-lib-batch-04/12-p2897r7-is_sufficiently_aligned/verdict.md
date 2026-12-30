# 12-p2897r7-is_sufficiently_aligned — 判定: DIFF

**特性**：P2897R7 std::is_sufficiently_aligned（C++26）
**为什么引入**：检查指针是否满足给定对齐 N 的前置条件（assume_aligned 前提）。
**规范 / 文档**：cppreference local: en/cpp/memory/is_sufficiently_aligned.html；ISO /mnt/sda3/diabloforum/cxx-2026-12-02/views.multidim.html / memory.html。

## 实测（-std=c++26 -O0 三方；完整矩阵见 result.txt）
- **case.cpp**：alignas(64) buf / alignas(8) b2，`is_sufficiently_aligned<64/8/1>` 四个值。**gcc cc=0 run 输出 `1 0 1 1`（md5 0008fc87bc938bcf490db1e1edea8435）**；clangctl(gcc16 headers) cc=0 同 md5。
- **ftlc cc=1**：`error: use of undeclared identifier 'is_sufficiently_aligned'`；min 同。
- **FTM**：`__cpp_lib_is_sufficiently_aligned` ftlc 未定义、gcc 202411L（#701 家族）。
- **判定依据**：gcc(=clangctl) 接受、ftlc 拒绝 → DIFF 候选（查重 `is_sufficiently_aligned` total=0）。

**判定：DIFF**
