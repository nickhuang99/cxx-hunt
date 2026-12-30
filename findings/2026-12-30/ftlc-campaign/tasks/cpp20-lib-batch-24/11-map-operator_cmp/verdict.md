# 11-map-operator_cmp — operator==,<=> (std::map) — `-std=c++20 -O0`

**判定：支持**

- **feature**：`operator==,<=> (std::map)`（C++20 容器族；提案 P1614R2；ISO 条款 [map] / [associative.map.syn]）
- **cppreference**：本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/map/operator_cmp.html`
- **ISO 草案**：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（[map] / [associative.map.syn]）
- **为什么引入**：C++20 用 `operator<=>`（对 `pair<const Key,T>` 的 synth-three-way 字典序）与 `operator==` 取代 map 的六个关系运算符。
- **用例**（`case.cpp`）：eq/ne/lt/gt、`<=>`、值不同键相同、前缀序（键少者小）、string 键、映射类型只有 `<`+`==` 时 `<=>` 回退 synth-three-way。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | afa54c4d0743 |
| clang 23.1.7 | 0 | 0 | afa54c4d0743 |
| ftlc 0.5.5 | 0 | 0 | afa54c4d0743 |

- **三方同输出**：true
- **FTM（-dM -E 实测）**：`__cpp_lib_erase_if` 三方 202002L；`__cpp_lib_span` 三方 202002L；`__cpp_lib_concepts` ftlc 202002L vs gcc=clang 202207L（known #701 族，只记备注，不影响 verdict）。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件仅在 mktemp 沙盒。
