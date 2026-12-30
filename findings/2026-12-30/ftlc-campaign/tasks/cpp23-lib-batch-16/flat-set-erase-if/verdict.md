# flat-set-erase-if — 判定: 支持

**特性**：erase_if(std::flat_set) (P1222R4) | **page**：`container/flat set/erase if`
**为什么引入**：erase all elements satisfying pred, stable order preserved.
**引用**：cppreference 本地镜像 `en/cpp/container/flat_set/erase_if.html` ; ISO 草案 /tmp 本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/` (P1222R4)

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc `FTLC_NOCACHE=1`; clang 用 libstdc++ 16.2.0 头（`-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++ -lm`）

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 4e8bfd40a1f7d488001faa7d9adbb1a3 | `n=3: 1 3 5 sz=3~m=0~` |
| clang 23.1.7 | 0 | 0 | 4e8bfd40a1f7d488001faa7d9adbb1a3 | `n=3: 1 3 5 sz=3~m=0~` |
| ftlc 0.5.5 | 0 | 0 | 4e8bfd40a1f7d488001faa7d9adbb1a3 | `n=3: 1 3 5 sz=3~m=0~` |

## 判定依据（支持）
- 三方编译 rc=0、运行 rc=0、stdout md5 逐字节一致（4e8bfd40a1f7d488001faa7d9adbb1a3）。
- 穿透性用例覆盖典型用法 + 边界（空范围/重复键/自定义比较器/跨容器范围），详见 case.cpp。

