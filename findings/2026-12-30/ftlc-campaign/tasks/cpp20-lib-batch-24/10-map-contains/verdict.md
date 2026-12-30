# 10-map-contains — std::map::contains — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::map::contains`（C++20 容器族；提案 P0458R2；ISO 条款 [associative.reqmts.general]）
- **cppreference**：本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/map/contains.html`
- **ISO 草案**：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（[associative.reqmts.general]）
- **为什么引入**：map 的 bool 成员查询；C++20 起也提供透明比较器下的异构重载。
- **用例**（`case.cpp`）：含/不含、erase 后 false、operator[] 插入后 true、空 map、`std::less<>` 下用 const char* 查 string 键、const map、新键插入后查询。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | fc4bd3e489b9 |
| clang 23.1.7 | 0 | 0 | fc4bd3e489b9 |
| ftlc 0.5.5 | 0 | 0 | fc4bd3e489b9 |

- **三方同输出**：true
- **FTM（-dM -E 实测）**：`__cpp_lib_erase_if` 三方 202002L；`__cpp_lib_span` 三方 202002L；`__cpp_lib_concepts` ftlc 202002L vs gcc=clang 202207L（known #701 族，只记备注，不影响 verdict）。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件仅在 mktemp 沙盒。
