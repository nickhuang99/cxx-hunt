# 07-n3779-complex-udl — 支持

**feature**：User-defined Literals for std::complex · **paper**：N3779
- **规范/为什么引入**：N3779 在 `<complex>` 提供 `operator""i`/`operator""if`（浮点字面量后缀，产生 `complex<double>`/`complex<float>`，`std::literals::complex_literals`，C++14）。
- **用例**：`case.cpp`：`using namespace std::literals; 1.0+2.0i`、`3.0if`、`4.0i*2.0`、类型 width 断言、复数乘法结果 `-16+8i`、abs。
- **三方实测**：gcc/clang/ftlc 全 cc=0, run=0，md5 `6a91ee65818debbc9fe44abc62f17a8f`（含 `ftm=201309L`，三方 `__cpp_lib_complex_udls=201309L` 同）一致 → **支持**。
- **探针**：`q2`：`std::complex<double> z = 2i;`（整型字面量后缀，N3779 只定义浮点字面量）— gcc cc=1 拒，clang cc=0 收（扩展），ftlc cc=0 收 → **gcc≠clang**，按规则不算 ftlc DIFF，仅记录。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`（clang 链接需 `-lm`）。
