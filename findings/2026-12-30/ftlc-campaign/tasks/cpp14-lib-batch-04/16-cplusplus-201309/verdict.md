# 16-cplusplus-201309 — DIFF（std-mode：ftlc __cplusplus 恒为 202302L；docs/differences.md:33-35 声明 by design）

**feature**：201309L（compiler support/14 FTM 值日期：`__cpp_sized_deallocation`、`__cpp_lib_complex_udls`、`__cpp_lib_is_null_pointer`）· **page**：compiler support/14
- **规范/为什么引入**：cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/compiler_support/14.html` 的 FTM 表；201309L 是 C++14 三个库/语言 FTM 的值日期（SD-6）。顺带验证 `__cplusplus == 201402L`（C++14）。
- **用例**：`case.cpp`：打印 `__cplusplus` 与三个 201309L FTM 值。
- **三方实测**：gcc/clang cc=0/run=0 md5 `57999fa0c5d9dc2dba5e1ac9623bf29f`（`cplusplus=201402 is14=0 sized=201309 cplx=201309 nullp=201309`）；ftlc cc=0/run=0 md5 `09df2c605738a5a3409fc4a4e826ed3d`（`cplusplus=202302 ...`）。
- **DIFF**：三个 201309L 宏值三方一致；差异仅在 `__cplusplus`（ftlc 恒 202302L）。ftlc `docs/differences.md:33-35` 明确「C++ is C++23 (__cplusplus is 202302); every -std=c++ below c++26 compiles C++23」→ **documented (by design), no issue**。与 #16（closed, by design）、cpp17-lang-batch-01 n4267/n3922、cpp17-lang-batch-04 06 同族（同族已知问题，不新开）。
- **min repro**：`min_cplusplus.cpp` 显示三方输出差异。
- **备注**：本清单里的「201309L」字面行来自 cppreference compiler support/14 的锚点 id，按 FTM 值处理。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`，ftlc FTLC_NOCACHE=1。
