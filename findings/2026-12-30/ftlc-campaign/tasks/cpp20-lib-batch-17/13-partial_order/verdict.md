# 13-partial_order — partial_order (P0768R1 / C++20) — `-std=c++20 -O0`

**判定：支持**
- **feature**：partial_order · **paper**：P0768R1 · **cxx std**：C++20 · **page**：cppreference `cpp/utility/compare/partial_order`
- **为什么引入**：CPO：偏序（NaN 与任何值含自身均 unordered）。
- **用例** (`case.cpp`)：int、NaN->unordered、±0 等价、string、反对称性；neg_undefined_type.cpp（只有 < 的类型）三方 cc=1。
- **实测**：三方 cc=0 run=0 md5 60ac6f232f391daca7d85ed7c7fec1f8 一致（`int=111|nan_unordered=1|zero_equiv=1|str=1|anti=1|`）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
