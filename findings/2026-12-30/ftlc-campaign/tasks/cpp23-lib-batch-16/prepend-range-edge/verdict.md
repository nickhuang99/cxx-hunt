# prepend-range-edge — 判定: 支持

**特性**：prepend_range (P1206R7) | **page**：`container/forward list/prepend range`
**为什么引入**：same page duplicate row: edge inputs (lvalue custom range, views::iota, single-element vector) for prepend_range.
**引用**：cppreference 本地镜像 `en/cpp/container/forward_list/prepend_range.html` ; ISO 草案 /tmp 本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/` (P1206R7)

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc `FTLC_NOCACHE=1`; clang 用 libstdc++ 16.2.0 头（`-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++ -lm`）

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | f9b9cc665f2a78392897eec8250601c9 | `7 1 2 3 10 20 30 ~` |
| clang 23.1.7 | 0 | 0 | f9b9cc665f2a78392897eec8250601c9 | `7 1 2 3 10 20 30 ~` |
| ftlc 0.5.5 | 0 | 0 | f9b9cc665f2a78392897eec8250601c9 | `7 1 2 3 10 20 30 ~` |

## 判定依据（支持）
- 三方编译 rc=0、运行 rc=0、stdout md5 逐字节一致（f9b9cc665f2a78392897eec8250601c9）。
- 穿透性用例覆盖典型用法 + 边界（空范围/重复键/自定义比较器/跨容器范围），详见 case.cpp。

