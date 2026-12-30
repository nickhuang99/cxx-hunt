# pair-basic-common-reference — 判定: 支持

**特性**：basic_common_reference<std::pair> (P2165R4) | **page**：`utility/pair/basic common reference`
**为什么引入**：gives std::pair a common_reference type (per-element common references) so pairs participate in common_reference_with / ranges projections like tuples
**引用**：cppreference 本地镜像 `en/cpp/utility/pair/basic_common_reference.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/` (P2165R4)

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc `FTLC_NOCACHE=1`; clang 用 libstdc++ 16.2.0 头（`-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++`）

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | adfc493e9227f6ea6c0a0c72ff6a9d17 | `r1=1 r2=2 conv=1 ok=1~` |
| clang 23.1.7 | 0 | 0 | adfc493e9227f6ea6c0a0c72ff6a9d17 | `r1=1 r2=2 conv=1 ok=1~` |
| ftlc 0.5.5 | 0 | 0 | adfc493e9227f6ea6c0a0c72ff6a9d17 | `r1=1 r2=2 conv=1 ok=1~` |


## 判定依据（支持）
- 三方 cc=0 rc=0 同输出（md5 adfc493e9227f6ea6c0a0c72ff6a9d17）；`static_assert` 直接断言 [pair.helper] 的 type 公式：
  `common_reference_t<pair<int,int>&, pair<long,const int>&> == pair<long, const int&>`（注意第一元素是 long 值、第二元素 const int&）。
- 负例 `has_cref<pair&,int&>::value == false`（无公共引用）三方一致。
