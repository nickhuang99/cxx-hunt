# sorted-unique — 判定: 支持

**特性**：sorted_unique_t / sorted_unique (P1222R4) | **page**：`container/sorted unique`
**为什么引入**：disambiguation tag type sorted_unique_t plus inline constexpr object sorted_unique for flat_set/flat_map constructors.
**引用**：cppreference 本地镜像 `en/cpp/container/sorted_unique.html` ; ISO 草案 /tmp 本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/` (P1222R4)

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc `FTLC_NOCACHE=1`; clang 用 libstdc++ 16.2.0 头（`-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++ -lm`）

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | c783484badba5063cab488e06f05fca1 | `eq=1 a=3 m=2 m0=10 p=1~` |
| clang 23.1.7 | 0 | 0 | c783484badba5063cab488e06f05fca1 | `eq=1 a=3 m=2 m0=10 p=1~` |
| ftlc 0.5.5 | 0 | 0 | c783484badba5063cab488e06f05fca1 | `eq=1 a=3 m=2 m0=10 p=1~` |

## 判定依据（支持）
- 三方编译 rc=0、运行 rc=0、stdout md5 逐字节一致（c783484badba5063cab488e06f05fca1）。
- 穿透性用例覆盖典型用法 + 边界（空范围/重复键/自定义比较器/跨容器范围），详见 case.cpp。

