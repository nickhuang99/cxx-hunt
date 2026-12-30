# p2264r7-assert-macro — Making assert() macro user friendly

**判定：DIFF**

- **规范**：P2264R7；P2264R7 把 assert 宏改成变参宏 assert(...)，支持附加消息（如 assert(x, "msg {}", v)）。
- **文档**：cppreference error/assert.html；ISO [cassert.syn]（C++26 assert(...)）；ISO [assertions]
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）
- **实测**（-std=c++26 -O0）：gcc_cc=1 clang_cc=1 ftlc_cc=0 run_same=None；详见 result.txt 与 cmd.txt
- **依据/备注**：gcc cc=1 'macro assert passed 3 arguments, but takes just 1'（用的是 glibc /usr/include/assert.h 非变参）；clang cc=1 同；ftlc cc=0 且 run 输出 'passed|unreachable' —— 不仅接受变参，还在 assert(x==6,...) 为假时没有 abort（单参 assert(0&&"boom") 在 ftlc 上会 abort rc=134）→ DIFF，issue-draft.md

