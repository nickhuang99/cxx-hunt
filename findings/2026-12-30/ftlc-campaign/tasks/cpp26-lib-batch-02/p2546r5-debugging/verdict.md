# p2546r5-debugging — <debugging>: Debugging support (FTM)*

**判定：DIFF**

- **规范**：P2546R5P2810R4；P2546R5/P2810R4 引入 <debugging>（is_debugger_present / breakpoint / breakpoint_if_debugging），让程序可查询/触发调试断点。
- **文档**：cppreference utility/is_debugger_present.html / breakpoint.html；ISO [debugging]
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）
- **实测**（-std=c++26 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=1 run_same=None；详见 result.txt 与 cmd.txt
- **依据/备注**：gcc cc=0 run=0 'dbg=0'（需 -lstdc++exp 链接 is_debugger_present 默认定义）；clang cc=0 run=0 'dbg=0'；ftlc cc=1 'use of undeclared identifier is_debugger_present'（<debugging> 头不提供符号）→ DIFF，issue-draft.md

