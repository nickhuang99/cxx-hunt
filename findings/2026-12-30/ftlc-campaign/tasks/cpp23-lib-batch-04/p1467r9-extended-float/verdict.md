# p1467r9-extended-float — 判定: 支持

**特性**：P1467R9「Standard names and library support for extended floating-point types」（C++23）
**为什么引入**：为 `_Float16/_Float32/_Float64/_Float128/__bf16` 等在 `<stdfloat>` 中定名 `std::float16_t/float32_t/float64_t/float128_t/bfloat16_t`，并规定特征宏 `__STDCPP_FLOAT32_T__` 等；让宽/半精度浮点可移植。cppreference `types/floating.html`、`header/stdfloat.html`，feature_test 对应 `__STDCPP_*_T__`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode `-std=c++23 -O0`；完整矩阵见 result.txt。

**正例 case.cpp**：`std::float32_t x=1.5f; std::float64_t y=2.5;` 输出 `1 1 1.5 2.5`；gcc cc=0 与 ftlc cc=0 一致（md5 f300a352a2759e258fab0e2996a36ca9）。补充探针（临时）：`sizeof(float32_t)=4, sizeof(float16_t)=2, is_same_v<float32_t,float>=0, is_same_v<float64_t,double>=0` 三方（gcc=ftlc）一致；`__STDCPP_FLOAT16_T__/32/64/128` ftlc 与 gcc 均定义。

**clang 23.1.7 不适用**：本机 clang 23.1.7 在 `-std=c++23` 下不认 `_Float32`（`unknown type name '_Float32'`），也不定义 `__STDCPP_FLOAT*_T__`，libstdc++ 16 的 `<stdfloat>` 因此不声明 `std::float32_t` → clang cc=1（环境限制，非 ftlc 问题；gcc 16.2.0 与 ftlc 均有）。
**判定：支持**（ftlc=gcc，clang toolchain 本身缺 extended float）。
