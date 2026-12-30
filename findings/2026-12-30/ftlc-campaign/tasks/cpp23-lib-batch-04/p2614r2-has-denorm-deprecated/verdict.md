# p2614r2-has-denorm-deprecated — 判定: DIFF

**特性**：P2614R2「Deprecating std::numeric_limits::has_denorm」（C++23）
**为什么引入**：弃用 `numeric_limits::has_denorm` / `has_denorm_loss`（以及 `float_denorm_style` 枚举）—— 支持 denorm 值为必填（`denorm_present`），旧“可选”表述产生错误信息，故标 deprecated（非移除）。cppreference `types/numeric_limits/has_denorm.html`，ISO [depr.numeric.limits.has.denorm] D.11：类型定名在 `namespace std { enum float_denorm_style ...; }`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode `-std=c++23 -O0`；完整矩阵见 result.txt。

**正例 case.cpp**：`std::float_denorm_style s = std::numeric_limits<double>::has_denorm;` 输出 `1 1`（s==denorm_present）；三方 cc=0、run_rc=0、输出 md5 4439a7a296ee24e78e402d0cd534fa27。

**边界 diff_global_float_denorm_style.cpp**：`float_denorm_style::denorm_present` 在**全局命名空间**未加 `std::` —— gcc cc=1、clang cc=1（`'float_denorm_style' has not been declared; did you mean 'std::float_denorm_style'?`）；**ftlc cc=0 且运行输出 `1`**。复现最小化：repro_min.cpp（不 include 任何头）：`int main(){ return (int)float_denorm_style::denorm_present; }` ftlc=0、gcc=1、clang=1（ftlc 编译通过并执行，退出码 1）；`std::is_same_v<float_denorm_style, std::float_denorm_style>=1`，且枚举子 `denorm_present`/`round_to_nearest` 也全局可见（探针）。ftlc 源码 04df8fc `src/rt/prelude/utility.hpp:18-20` 把 `float_round_style`/`float_denorm_style` 及枚举子直接写在 prelude 顶层（未进 `std::`）。
**判定：DIFF**（gcc=clang 拒绝、ftlc 接受 → 候选 bug；issue-draft.md）。
