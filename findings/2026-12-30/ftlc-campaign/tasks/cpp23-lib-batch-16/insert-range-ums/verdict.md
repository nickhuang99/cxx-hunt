# insert-range-ums — 判定: 支持

**特性**：insert_range (P1206R7) | **page**：`container/unordered multiset/insert range`
**为什么引入**：duplicate row: insert_range with empty range and from a second unordered_multiset.
**引用**：cppreference 本地镜像 `en/cpp/container/unordered_multiset/insert_range.html` ; ISO 草案 /tmp 本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/` (P1206R7)

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc `FTLC_NOCACHE=1`; clang 用 libstdc++ 16.2.0 头（`-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++ -lm`）

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 6ac29311bc2dc4f53704470b12122e25 | `sz=5 a=2 bb=2 c=1~` |
| clang 23.1.7 | 0 | 0 | 6ac29311bc2dc4f53704470b12122e25 | `sz=5 a=2 bb=2 c=1~` |
| ftlc 0.5.5 | 0 | 0 | 6ac29311bc2dc4f53704470b12122e25 | `sz=5 a=2 bb=2 c=1~` |

## 判定依据（支持）
- 三方编译 rc=0、运行 rc=0、stdout md5 逐字节一致（6ac29311bc2dc4f53704470b12122e25）。
- 穿透性用例覆盖典型用法 + 边界（空范围/重复键/自定义比较器/跨容器范围），详见 case.cpp。

