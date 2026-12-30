# 14-compare_strong_order_fallback — compare_strong_order_fallback (P0768R1 / C++20) — `-std=c++20 -O0`

**判定：支持**
- **feature**：compare_strong_order_fallback · **paper**：P0768R1 · **cxx std**：C++20 · **page**：cppreference `cpp/utility/compare/compare_strong_order_fallback`
- **为什么引入**：CPO：在无 <=> 时用 <、== 合成 strong_ordering（三态），使旧类型也能参与强序比较。
- **用例** (`case.cpp`)：int、仅 < 与 == 的 Old 类型（less/equal/greater 三态）、带 <=> 的 Has3W；neg_no_lt.cpp（无 </==）三方 cc=1。
- **实测**：三方 cc=0 run=0 md5 ea6534a2e6ccc1017af52c13ba8de9f3 一致（`int=111|old=111|has3w=1|`）；neg 三方 cc=1。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
