# lwg3617-explicit-object-operator — 判定: 支持

**特性**：LWG3617「Deduction guides update for explicit object parameter call operators」（C++23）
**为什么引入**：std::function 的推导指引/CTAD 更新以支持显式对象参数（`this S& self`）的 `operator()`，使 `std::function f = S{};` 在 C++23 仍能推导。cppreference `utility/functional/function/deduction_guides.html`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode `-std=c++23 -O0`；完整矩阵见 result.txt。

**正例 case.cpp**：`struct S { int v; int operator()(this S& self, int x){ return self.v + x; } }; std::function f = s;` 输出 `15`；三方 cc=0、run_rc=0、输出 md5 8c9eb686bf3eb5bd83d9373eadf6504b。

**反例 neg_const_qual.cpp**：显式对象成员函数带 const 限定（`this S& self ... const`）—— 非法，三方均 cc=1（gcc `explicit object member function ... cannot have cv-qualifier`；clang 同；ftlc `static member function 'operator()' cannot have cv-qualifier`）。
**判定：支持**。
