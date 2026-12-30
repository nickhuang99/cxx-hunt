# 13-deque-erase2 — std::erase / std::erase_if (std::deque) — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::erase / std::erase_if (std::deque)`（C++20 容器族；提案 P1209R0；ISO 条款 [deque.erasure]）
- **cppreference**：本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/deque/erase2.html`
- **ISO 草案**：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（[deque.erasure]）
- **为什么引入**：为 deque 增加容器感知的 `erase(c,value)` / `erase_if(c,pred)`，返回删除个数。
- **用例**（`case.cpp`）：删全 1（3 个）、删不存在的值=0、erase_if 删 >2、全删后 empty 且空容器 erase=0、单元素删除、首尾边界、无匹配=0、存活者顺序保持。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 957c061182f8 |
| clang 23.1.7 | 0 | 0 | 957c061182f8 |
| ftlc 0.5.5 | 0 | 0 | 957c061182f8 |

- **三方同输出**：true
- **FTM（-dM -E 实测）**：`__cpp_lib_erase_if` 三方 202002L；`__cpp_lib_span` 三方 202002L；`__cpp_lib_concepts` ftlc 202002L vs gcc=clang 202207L（known #701 族，只记备注，不影响 verdict）。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件仅在 mktemp 沙盒。
