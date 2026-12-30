# p0543r3-saturation-arithmetic — Saturation Arithmetic (FTM)*

**判定：支持**

- **规范**：P0543R3；P0543R3（P3222R0 改名）引入 saturating_add/sub/mul/div/saturate_cast，整数饱和运算。
- **文档**：cppreference numeric/add_sat.html / saturate_cast.html；ISO [numeric.sat.func]
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）
- **实测**（-std=c++26 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=True；详见 result.txt 与 cmd.txt
- **依据/备注**：三方 cc=0 run=0 输出一致（饱和值 + constexpr static_assert 通过）；最终名 saturating_* ; ftlc __cpp_lib_saturation_arithmetic=202603L；gcc 名字是 saturating_add 而非 add_sat（P3222R0 之后）

