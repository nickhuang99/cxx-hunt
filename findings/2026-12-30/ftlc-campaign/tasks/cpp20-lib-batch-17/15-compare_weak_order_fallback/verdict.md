# 15-compare_weak_order_fallback — compare_weak_order_fallback (P0768R1 / C++20) — `-std=c++20 -O0`

**判定：支持**
- **feature**：compare_weak_order_fallback · **paper**：P0768R1 · **cxx std**：C++20 · **page**：cppreference `cpp/utility/compare/compare_weak_order_fallback`
- **为什么引入**：CPO：无 <=> 时由 </== 合成 weak_ordering（等价语义）。
- **用例** (`case.cpp`)：int、Old(<,==)、double；neg_no_eq.cpp（有 < 无 ==）三方 cc=1。
- **实测**：三方 cc=0 run=0 md5 95b79302affe56feac69030cf727d4c3 一致（`int=111|old=111|dbl=1|`）；neg 三方 cc=1。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
