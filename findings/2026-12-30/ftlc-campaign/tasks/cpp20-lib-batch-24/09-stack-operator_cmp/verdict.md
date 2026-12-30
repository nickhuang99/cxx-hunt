# 09-stack-operator_cmp — operator==,<=> (std::stack) — `-std=c++20 -O0`

**判定：支持**

- **feature**：`operator==,<=> (std::stack)`（C++20 容器族；提案 P1614R2；ISO 条款 [stack.syn]）
- **cppreference**：本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/stack/operator_cmp.html`
- **ISO 草案**：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（[stack.syn]）
- **为什么引入**：C++20 为 stack 增加 `operator<=>`（约束 `three_way_comparable<Container>`，比较底层容器）及 `operator==`，其余关系运算由改写得到。
- **用例**（`case.cpp`）：eq/ne/lt/gt/le/ge、`<=>` 对 int、vector 作底层容器、空栈更小；`HasSpaceship<deque<int>>`/`<vector<int>>` 为真；元素类型只有 `<`+`==`（非 three_way_comparable 容器）时 `<=>` 由 [over.match.oper] 改写到 `<`，表达式仍可用（nothree_lt=1）。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 4994fe1aef0c |
| clang 23.1.7 | 0 | 0 | 4994fe1aef0c |
| ftlc 0.5.5 | 0 | 0 | 4994fe1aef0c |

- **三方同输出**：true
- **FTM（-dM -E 实测）**：`__cpp_lib_erase_if` 三方 202002L；`__cpp_lib_span` 三方 202002L；`__cpp_lib_concepts` ftlc 202002L vs gcc=clang 202207L（known #701 族，只记备注，不影响 verdict）。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件仅在 mktemp 沙盒。
