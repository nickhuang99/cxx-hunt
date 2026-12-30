# span-begin-cbegin — 判定: 支持

**特性**：span::begin, span::cbegin | **page**：`span/begin` | **paper**：P0122R7
**为什么引入**：为什么引入：C++20 span 迭代器接口（begin/cbegin），C++23 仅为页面标注一致。
**引用**：cppreference 本地镜像 `en/cpp/container/span/begin.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; FTLC_NOCACHE=1 for ftlc; clang uses libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 53ec1556c9a8d23e210f3016716c7986 | `'first=1 new=2 dist=4\ncfirst=2 empty_begin_eq_end=1 ce=1 fx=2 cb=2\n'` |
| clang 23.1.7 | 0 | 0 | 53ec1556c9a8d23e210f3016716c7986 | `'first=1 new=2 dist=4\ncfirst=2 empty_begin_eq_end=1 ce=1 fx=2 cb=2\n'` |
| ftlc 0.5.5 | 0 | 0 | 53ec1556c9a8d23e210f3016716c7986 | `'first=1 new=2 dist=4\ncfirst=2 empty_begin_eq_end=1 ce=1 fx=2 cb=2\n'` |

## 判定依据（支持）
- 三方 compile rc=0、run rc=0，stdout md5 逐字节一致（53ec1556c9a8d23e210f3016716c7986）。
- 备注：ftlc 对 `constexpr span` 上的 static_assert 报 `-Wstatic-assert-unchecked`（未求值静默放过），rc/输出不受影响，属 #888/#925 一族已知行为，不在本批报新 issue。
