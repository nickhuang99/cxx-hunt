# p2833r2-freestanding-inout-expected-span — Freestanding Library: std::inout, std::expected, std::span (FTM)*

**判定：ftlc-unsupported**

- **规范**：P2833R2；P2833R2 把 std::inout_ptr、<expected>、<span> 纳入 freestanding 设施。
- **文档**：cppreference freestanding.html；ISO [compliance]
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）
- **实测**（-std=c++26 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=True；详见 result.txt 与 cmd.txt
- **依据/备注**：hosted 正例 三方 cc=0 run=0 输出一致 '42 2 99'（inout_ptr(unique_ptr) 经外部函数重置为 99）；freestanding 模式 ftlc 无（-ffreestanding 被拒）；ftlc 无 __cpp_lib_freestanding_* 宏

