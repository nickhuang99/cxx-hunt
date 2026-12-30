# p2338r4-freestanding-charconv — Freestanding std::char_traits, std::errc and facilities in: <charconv>, <cstdlib>, <cstring>, <cwchar> (FTM)*

**判定：ftlc-unsupported**

- **规范**：P2338R4；P2338R4 把 std::char_traits、std::errc 以及 <charconv>/<cstdlib>/<cstring>/<cwchar> 的部分设施列为 freestanding。
- **文档**：cppreference freestanding.html；ISO [compliance]
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）
- **实测**（-std=c++26 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=True；详见 result.txt 与 cmd.txt
- **依据/备注**：hosted 正例 三方 cc=0 run=0 输出一致 '42 42 ec=0 errc=22 len=2'；freestanding 模式 ftlc 无（-ffreestanding 被拒 'not an option FTLC knows'）；ftlc 无 __cpp_lib_freestanding_* 宏（gcc 定义若干）

