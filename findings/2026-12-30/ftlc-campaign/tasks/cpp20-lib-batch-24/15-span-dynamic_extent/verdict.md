# 15-span-dynamic_extent — std::dynamic_extent — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::dynamic_extent`（C++20 容器族；提案 P0122R7；ISO 条款 [span.overview] / [views.span]）
- **cppreference**：本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/span/dynamic_extent.html`
- **ISO 草案**：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（[span.overview] / [views.span]）
- **为什么引入**：表示「运行期长度」的哨兵值 `size_t(-1)`，也是 std::span 的默认 extent 模板实参。
- **用例**（`case.cpp`）：等于 numeric_limits<size_t>::max()；span<int> 默认动态、span<int,4> 静态 4；from-array 构造、part span、subspan（默认动态）与 subspan<2,3>（静态 3）、first<2>/last<2>、as_bytes 的静态 extent 为 24、空 span。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 6838e2b6cced |
| clang 23.1.7 | 0 | 0 | 6838e2b6cced |
| ftlc 0.5.5 | 0 | 0 | 6838e2b6cced |

- **三方同输出**：true
- **FTM（-dM -E 实测）**：`__cpp_lib_erase_if` 三方 202002L；`__cpp_lib_span` 三方 202002L；`__cpp_lib_concepts` ftlc 202002L vs gcc=clang 202207L（known #701 族，只记备注，不影响 verdict）。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件仅在 mktemp 沙盒。
