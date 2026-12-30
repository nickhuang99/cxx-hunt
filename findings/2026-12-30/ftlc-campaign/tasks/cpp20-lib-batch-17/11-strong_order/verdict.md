# 11-strong_order — strong_order (P0768R1 / C++20) — `-std=c++20 -O0`

**判定：支持**
- **feature**：strong_order · **paper**：P0768R1 · **cxx std**：C++20 · **page**：cppreference `cpp/utility/compare/strong_order`
- **为什么引入**：CPO：对任意满足阈值的类型给出强全序（浮点区分 ±0 并给 NaN 全序，指针按严格全序）。
- **用例** (`case.cpp`)：int 比较、+0.0 vs -0.0 不相等且 >、NaN vs 0 非 0、string、反对称性；neg_int_only_weak.cpp（只有 < 的自定义类型应报错）。
- **实测**：三方 cc=0 run=0 md5 e32661663f664a31e6fdd945536f2a12 一致（`int=111|zero=1 gt=1|nan_neq=1|str=1|anti=1|`）；neg 三方 cc=1。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
