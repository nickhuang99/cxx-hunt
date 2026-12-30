# 20-multimap-find — std::multimap::find — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::multimap::find`（C++20 容器族；提案 —（C++14 异构 find；batch 按 page 表列入）；ISO 条款 [associative.reqmts.general] / [multimap]）
- **cppreference**：本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/multimap/find.html`
- **ISO 草案**：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（[associative.reqmts.general] / [multimap]）
- **为什么引入**：multimap 允许等价键，find 返回其中任意一个元素（要全部用 equal_range）；透明比较器下支持异构 find。
- **用例**（`case.cpp`）：找到的键属于等价键集合且落在 equal_range 内、equal_range 长度=count=3、缺失返回 end()、const 重载返回 const_iterator、空 multimap、`std::less<>` 下以 string_view / 字面量查 string 键、equal_range 与 count 一致。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | acfed2ff1c89 |
| clang 23.1.7 | 0 | 0 | acfed2ff1c89 |
| ftlc 0.5.5 | 0 | 0 | acfed2ff1c89 |

- **三方同输出**：true
- **FTM（-dM -E 实测）**：`__cpp_lib_erase_if` 三方 202002L；`__cpp_lib_span` 三方 202002L；`__cpp_lib_concepts` ftlc 202002L vs gcc=clang 202207L（known #701 族，只记备注，不影响 verdict）。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件仅在 mktemp 沙盒。
