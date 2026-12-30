# 12-weak_order — weak_order (P0768R1 / C++20) — `-std=c++20 -O0`

**判定：支持**
- **feature**：weak_order · **paper**：P0768R1 · **cxx std**：C++20 · **page**：cppreference `cpp/utility/compare/weak_order`
- **为什么引入**：CPO：弱全序（±0 等价，NaN 也参与排序但不等价于 0）。
- **用例** (`case.cpp`)：int、+0/-0 等价、NaN 非 0、string、反对称性；neg_int_only.cpp 三方 cc=1。
- **实测**：三方 cc=0 run=0 md5 46e62eb69603a0e0fbda8e8a9fd3a804 一致（`int=111|zero_equiv=1|nan_neq=1|str=1|anti=1|`）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
