# span-end-cend — 判定: 支持

**特性**：span::end, span::cend | **page**：`span/end` | **paper**：P0122R7
**为什么引入**：为什么引入：C++20 span 迭代器接口（end/cend）。
**引用**：cppreference 本地镜像 `en/cpp/container/span/end.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; FTLC_NOCACHE=1 for ftlc; clang uses libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | c662450b98feb7240ba432468b7539f6 | `'last=5 n=4 cend_last=5 empty_eq=1 fxlast=9 cend=1\n'` |
| clang 23.1.7 | 0 | 0 | c662450b98feb7240ba432468b7539f6 | `'last=5 n=4 cend_last=5 empty_eq=1 fxlast=9 cend=1\n'` |
| ftlc 0.5.5 | 0 | 0 | c662450b98feb7240ba432468b7539f6 | `'last=5 n=4 cend_last=5 empty_eq=1 fxlast=9 cend=1\n'` |

## 判定依据（支持）
- 三方 compile rc=0、run rc=0，stdout md5 逐字节一致（c662450b98feb7240ba432468b7539f6）。
- 备注：ftlc 对 `constexpr span` 上的 static_assert 报 `-Wstatic-assert-unchecked`（未求值静默放过），rc/输出不受影响，属 #888/#925 一族已知行为，不在本批报新 issue。
