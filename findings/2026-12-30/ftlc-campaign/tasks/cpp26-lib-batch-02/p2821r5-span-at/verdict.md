# p2821r5-span-at — std::span::at() (FTM)*

**判定：支持**

- **规范**：P2821R5；P2821R5 给 std::span 增加 at()（带边界检查，越界抛 std::out_of_range）。
- **文档**：cppreference container/span/at.html；ISO [span.elem]
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）
- **实测**（-std=c++26 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=True；详见 result.txt 与 cmd.txt
- **依据/备注**：三方 cc=0 run=0 输出一致 '10 40|threw|empty-threw'（at(0)/at(3) 正常，at(4) 抛 out_of_range，空 span at(0) 抛）；ftlc __cpp_lib_span=202002L（gcc16/clang 202311L）→ known #701 类

