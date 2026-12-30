# p2407r5-freestanding-partial-classes — Freestanding Library: Partial Classes (FTM)*

**判定：ftlc-unsupported**

- **规范**：P2407R5；P2407R5 让 string_view/optional/variant/expected/span 等类成为部分 freestanding 设施（部分成员标 // freestanding）。
- **文档**：cppreference freestanding.html；ISO [compliance]
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）
- **实测**（-std=c++26 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=True；详见 result.txt 与 cmd.txt
- **依据/备注**：hosted 正例 三方 cc=0 run=0 输出一致 '3 5 x'；freestanding 模式 ftlc 无（-ffreestanding 被拒）；ftlc 无 __cpp_lib_freestanding_* 宏

