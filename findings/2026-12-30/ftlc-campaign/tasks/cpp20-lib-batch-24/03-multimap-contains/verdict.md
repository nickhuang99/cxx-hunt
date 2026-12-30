# 03-multimap-contains — std::multimap::contains — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::multimap::contains`（C++20 容器族；提案 P0458R2；ISO 条款 [associative.reqmts.general] (a.contains(k) / a_tran.contains(ke))）
- **cppreference**：本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/multimap/contains.html`
- **ISO 草案**：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（[associative.reqmts.general] (a.contains(k) / a_tran.contains(ke))）
- **为什么引入**：为关联容器提供返回 bool 的成员查询（等效于 `find(k) != end()`），C++20 另有透明比较器下的异构重载。
- **用例**（`case.cpp`）：含/不含键 1/2/9，count(1)=2；erase 掉一个 1 后仍 contains；erase 掉全部后 false；空容器；`std::less<>` 透明比较器下用 const char* 查 string 键（无临时对象）；const 容器；插入后再查。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 90347803322c |
| clang 23.1.7 | 0 | 0 | 90347803322c |
| ftlc 0.5.5 | 0 | 0 | 90347803322c |

- **三方同输出**：true
- **FTM（-dM -E 实测）**：`__cpp_lib_erase_if` 三方 202002L；`__cpp_lib_span` 三方 202002L；`__cpp_lib_concepts` ftlc 202002L vs gcc=clang 202207L（known #701 族，只记备注，不影响 verdict）。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件仅在 mktemp 沙盒。
