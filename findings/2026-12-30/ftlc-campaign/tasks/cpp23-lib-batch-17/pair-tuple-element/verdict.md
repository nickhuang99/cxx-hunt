# pair-tuple-element — 判定: 支持

**特性**：std::tuple_element<std::pair> (P2165R4) | **page**：`utility/pair/tuple element`
**为什么引入**：tuple-protocol element types for std::pair (including cv-qualified pair)
**引用**：cppreference 本地镜像 `en/cpp/utility/pair/tuple_element.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/` (P2165R4)

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc `FTLC_NOCACHE=1`; clang 用 libstdc++ 16.2.0 头（`-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++`）

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 69a49d32f58bc51015448ce9b5c97893 | `a=5 b=y~` |
| clang 23.1.7 | 0 | 0 | 69a49d32f58bc51015448ce9b5c97893 | `a=5 b=y~` |
| ftlc 0.5.5 | 0 | 0 | 69a49d32f58bc51015448ce9b5c97893 | `a=5 b=y~` |


## 判定依据（支持）
- 三方 cc=0 rc=0 同输出（md5 69a49d32f58bc51015448ce9b5c97893）。
- 覆盖 tuple_element_t<0/1,pair>、const pair → const int、const volatile pair → const volatile int、tuple_size_v==2 与结构化绑定引用改写。
- 注：`tuple_element<I, pair&>` / `pair&&` 在 gcc 16.2.0 libstdc++ 亦不完整（三方同样 cc=1），不属本特性范围。
