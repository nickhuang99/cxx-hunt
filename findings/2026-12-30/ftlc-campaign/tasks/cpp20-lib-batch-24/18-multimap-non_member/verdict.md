# 18-multimap-non_member — multimap non-member functions — `-std=c++20 -O0`

**判定：支持**

- **feature**：`multimap non-member functions`（C++20 容器族；提案 P1614R2；ISO 条款 [multimap.overview] / [associative.map.syn]）
- **cppreference**：本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/multimap.html`
- **ISO 草案**：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（[multimap.overview] / [associative.map.syn]）
- **为什么引入**：multimap 页 Non-member 表：C++20 `operator==` 与 `operator<=>`（对 pair 的 synth-three-way 字典序），以及 std::swap、erase_if。
- **用例**（`case.cpp`）：六关系与 `<=>`、前缀序、等价键插入顺序影响 `==`（o1==o2 为 0）；std::swap 的 noexcept；erase_if 计数；string 键。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | d36ccf64f954 |
| clang 23.1.7 | 0 | 0 | d36ccf64f954 |
| ftlc 0.5.5 | 0 | 0 | d36ccf64f954 |

- **三方同输出**：true
- **FTM（-dM -E 实测）**：`__cpp_lib_erase_if` 三方 202002L；`__cpp_lib_span` 三方 202002L；`__cpp_lib_concepts` ftlc 202002L vs gcc=clang 202207L（known #701 族，只记备注，不影响 verdict）。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件仅在 mktemp 沙盒。
