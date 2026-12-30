# 14-span-as_bytes — std::as_bytes / std::as_writable_bytes — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::as_bytes / std::as_writable_bytes`（C++20 容器族；提案 P0122R7；ISO 条款 [span.objectrep]）
- **cppreference**：本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/span/as_bytes.html`
- **ISO 草案**：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（[span.objectrep]）
- **为什么引入**：无需手写 reinterpret_cast 即可取得对象表示的 byte 视图；元素为 const 时 as_writable_bytes 不参与重载决议。
- **用例**（`case.cpp`）：静态 extent span 的 byte 数与 size_bytes() 一致；通过 as_writable_bytes 写一字节并观察 int 变化（本机小端）；动态 extent -> 动态 extent byte span；const span 的 as_writable_bytes 不可用（concept 探测为 0）、可变 span 为 1；空 span -> 空 byte span。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 9c56e0b6d0b0 |
| clang 23.1.7 | 0 | 0 | 9c56e0b6d0b0 |
| ftlc 0.5.5 | 0 | 0 | 9c56e0b6d0b0 |

- **三方同输出**：true
- **FTM（-dM -E 实测）**：`__cpp_lib_erase_if` 三方 202002L；`__cpp_lib_span` 三方 202002L；`__cpp_lib_concepts` ftlc 202002L vs gcc=clang 202207L（known #701 族，只记备注，不影响 verdict）。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件仅在 mktemp 沙盒。
