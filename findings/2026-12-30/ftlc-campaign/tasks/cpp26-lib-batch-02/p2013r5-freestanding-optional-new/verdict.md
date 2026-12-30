# p2013r5-freestanding-optional-new — Freestanding Language: Optional ::operator new

**判定：ftlc-unsupported**

- **规范**：P2013R5；P2013R5 让 freestanding 实现可选择是否提供可替换的全局 ::operator new（C++26 freestanding 语言特性）。
- **文档**：cppreference freestanding.html；ISO [compliance]
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）
- **实测**（-std=c++26 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=True；详见 result.txt 与 cmd.txt
- **依据/备注**：hosted 正例 三方 cc=0 run=0 输出一致 '7 1'；freestanding 模式 ftlc 不支持：-ffreestanding → ftlc: error: '-ffreestanding': not an option FTLC knows (rc=2；同 p1642r11)，-nostdlib → 'FTLC does not support it'；gcc/clang -ffreestanding -c 可用

