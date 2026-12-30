# 19-multimap-swap2 — std::swap (std::multimap) — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::swap (std::multimap)`（C++20 容器族；提案 —（std::swap 特化，C++20 前的 [multimap.special]）；ISO 条款 [multimap.overview]，对比 [stack.special]）
- **cppreference**：本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/multimap/swap2.html`
- **ISO 草案**：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（[multimap.overview]，对比 [stack.special]）
- **为什么引入**：为 multimap 特化 std::swap：调用 a.swap(b)，常数时间且 noexcept(noexcept(lhs.swap(rhs)))。
- **用例**（`case.cpp`）：交换后内容与大小互换、`noexcept(std::swap)` 与 `noexcept(a.swap(b))` 均为 1、空与非空交换、`using std::swap; swap(a,e);` 找到特化、string 键。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 316154909a12 |
| clang 23.1.7 | 0 | 0 | 316154909a12 |
| ftlc 0.5.5 | 0 | 0 | 316154909a12 |

- **三方同输出**：true
- **FTM（-dM -E 实测）**：`__cpp_lib_erase_if` 三方 202002L；`__cpp_lib_span` 三方 202002L；`__cpp_lib_concepts` ftlc 202002L vs gcc=clang 202207L（known #701 族，只记备注，不影响 verdict）。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件仅在 mktemp 沙盒。
