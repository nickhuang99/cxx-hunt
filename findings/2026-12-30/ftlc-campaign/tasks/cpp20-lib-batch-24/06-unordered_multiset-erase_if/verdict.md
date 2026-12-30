# 06-unordered_multiset-erase_if — std::erase_if (std::unordered_multiset) — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::erase_if (std::unordered_multiset)`（C++20 容器族；提案 P1209R0；ISO 条款 [unord.multiset.erasure]）
- **cppreference**：本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_multiset/erase_if.html`
- **ISO 草案**：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（[unord.multiset.erasure]）
- **为什么引入**：为 unordered_multiset 增加容器感知的 `erase_if`，返回删除个数，复杂度线性。
- **用例**（`case.cpp`）：删偶数（4 个）、再删 1、无匹配=0、全删=size、空容器=0、string 元素按长度删；生存者用 std::set/std::sort 归一化后比较（无序容器不固定遍历顺序）。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 1915026c004d |
| clang 23.1.7 | 0 | 0 | 1915026c004d |
| ftlc 0.5.5 | 0 | 0 | 1915026c004d |

- **三方同输出**：true
- **FTM（-dM -E 实测）**：`__cpp_lib_erase_if` 三方 202002L；`__cpp_lib_span` 三方 202002L；`__cpp_lib_concepts` ftlc 202002L vs gcc=clang 202207L（known #701 族，只记备注，不影响 verdict）。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件仅在 mktemp 沙盒。
