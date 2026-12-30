# p2864r2-enum-arithmetic-conversion — P2864R2 Removing deprecated arithmetic conversion on enumerations

**判定：支持**

- **规范依据**：P2864R2（C++26）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/expr.arith.conv.html`（stage 3 since C++26）+ [expr.operator]；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/usual_arithmetic_conversions.html`（Stage 3：enum 与不同 enum 或浮点之间为 ill-formed since C++26）
- **为什么引入**：C++20 把 enum+float / 不同 enum 之间的算术转换标为 deprecated；C++26 正式变为 ill-formed，消除隐式枚举转换的歧义。
- `case.cpp`：`enum E { A=1, B=2 }; int x = A + 1; int y = B - A;`（enum 与 int 仍合法，经整型提升）三方 cc=0、run_rc=0、stdout `2 1`（md5 `dde3a3e914b55cf3f3c3c80fb6f97347`）一致。
- 反例 `neg_enum_float.cpp`（`double d = A + 1.5;`）与 `neg_enum_enum.cpp`（`int x = A + B;`）：clang 23.1.7 cc=1（error）、gcc 16.2 默认只 warning（cc=0；加 `-pedantic-errors` cc=1）、ftlc 出相同的 deprecated-in-C++26 警告且 cc=0。**gcc 与 clang 不一致（gcc 不升级为错误）→ 按口径不算 DIFF**，记「支持（正例三方一致；非法写法 clang 拒、gcc/ftlc 警告）」。
- **结论**：**支持**。
- **FTM**：本特性无独立 FTM 或未定义（按 #701 记录）
- **实测矩阵**（-std=c++26 -O0，三方）：见 `result.txt`；命令见 `cmd.txt`。
