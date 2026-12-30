# 16-unordered_set-contains — std::unordered_set::contains — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::unordered_set::contains`（C++20 容器族；提案 P0458R2；ISO 条款 [unord.req.general]）
- **cppreference**：本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_set/contains.html`
- **ISO 草案**：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（[unord.req.general]）
- **为什么引入**：unordered_set 的 bool 成员查询；透明 Hash/KeyEqual 时支持异构查询（string_view / const char*）。
- **用例**（`case.cpp`）：含/不含、erase 后 false、insert 后 true、空容器、string 键、透明 Hash/Eq 下用 const char* 与 string_view 查询。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | d456520f75ca |
| clang 23.1.7 | 0 | 0 | d456520f75ca |
| ftlc 0.5.5 | 0 | 0 | d456520f75ca |

- **三方同输出**：true
- **FTM（-dM -E 实测）**：`__cpp_lib_erase_if` 三方 202002L；`__cpp_lib_span` 三方 202002L；`__cpp_lib_concepts` ftlc 202002L vs gcc=clang 202207L（known #701 族，只记备注，不影响 verdict）。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件仅在 mktemp 沙盒。
