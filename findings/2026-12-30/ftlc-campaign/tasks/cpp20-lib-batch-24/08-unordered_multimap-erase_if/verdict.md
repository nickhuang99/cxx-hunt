# 08-unordered_multimap-erase_if — std::erase_if (std::unordered_multimap) — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::erase_if (std::unordered_multimap)`（C++20 容器族；提案 P1209R0；ISO 条款 [unord.multimap.erasure]）
- **cppreference**：本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_multimap/erase_if.html`
- **ISO 草案**：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（[unord.multimap.erasure]）
- **为什么引入**：为 unordered_multimap 增加容器感知的 `erase_if`，谓词接收 `pair<const Key,T>`。
- **用例**（`case.cpp`）：按 key 删（2 个）、按 value 删、无匹配=0、全删、空容器=0、string 键（has_aa 变 0 / has_bb 保持 1）。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 302e052f7621 |
| clang 23.1.7 | 0 | 0 | 302e052f7621 |
| ftlc 0.5.5 | 0 | 0 | 302e052f7621 |

- **三方同输出**：true
- **FTM（-dM -E 实测）**：`__cpp_lib_erase_if` 三方 202002L；`__cpp_lib_span` 三方 202002L；`__cpp_lib_concepts` ftlc 202002L vs gcc=clang 202207L（known #701 族，只记备注，不影响 verdict）。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件仅在 mktemp 沙盒。
