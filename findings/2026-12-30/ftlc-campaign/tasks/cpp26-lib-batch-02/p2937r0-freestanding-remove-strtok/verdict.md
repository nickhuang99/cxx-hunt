# p2937r0-freestanding-remove-strtok — Freestanding: removing std::strtok (FTM)*

**判定：ftlc-unsupported**

- **规范**：P2937R0；P2937R0 把 std::strtok 移出 freestanding 设施（freestanding 实现不再需提供它）。
- **文档**：cppreference freestanding.html；ISO [cstring.syn] freestanding 标记
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）
- **实测**（-std=c++26 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=True；详见 result.txt 与 cmd.txt
- **依据/备注**：hosted 正例 三方 cc=0 run=0 输出一致 '3'；freestanding 探针：gcc -std=c++26 -ffreestanding -c 拒 strtok（'strtok was not declared'），clang 同；ftlc 无 freestanding 模式（-ffreestanding → 'not an option FTLC knows'）→ ftlc-unsupported（freestanding 特性，同 p1642r11 口径）

