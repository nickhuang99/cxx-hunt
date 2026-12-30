# tuple-like-helper-concepts — 判定: 支持

**特性**：tuple-like / pair-like helper concepts (P2165R4) | **page**：`utility/tuple`
**为什么引入**：exposition-only concepts unifying tuple-like types (pair/array/tuple/subrange) for tuple comparison, construction and conversion
**引用**：cppreference 本地镜像 `en/cpp/utility/tuple/tuple-like.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/` (P2165R4)

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc `FTLC_NOCACHE=1`; clang 用 libstdc++ 16.2.0 头（`-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++`）

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 368c0e1f76d34e4121a73721a75e9ad8 | `t=1,2 pair_eq=1 sub=3 s=ab~` |
| clang 23.1.7 | 0 | 0 | 368c0e1f76d34e4121a73721a75e9ad8 | `t=1,2 pair_eq=1 sub=3 s=ab~` |
| ftlc 0.5.5 | 0 | 0 | 368c0e1f76d34e4121a73721a75e9ad8 | `t=1,2 pair_eq=1 sub=3 s=ab~` |


## 判定依据（支持）
- 三方 cc=0 rc=0 同输出（md5 368c0e1f76d34e4121a73721a75e9ad8）；通过 tuple 协议可观察：tuple_size<pair>=2、array=3、tuple=2、ranges::subrange=2；pair→tuple 转换（P2165R4）、subrange 结构化绑定、array<string,2> 结构化绑定、`pair == make_pair` 成立。
- 注：tuple-like/pair-like 是 exposition-only 概念，无直接名字，只能经协议观察。std::complex 的 tuple_size 在 gcc 16.2.0 libstdc++16 也未定义（gcc cc=1），故本用例不含 complex。
