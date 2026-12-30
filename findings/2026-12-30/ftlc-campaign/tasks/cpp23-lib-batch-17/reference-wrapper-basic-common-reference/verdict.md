# reference-wrapper-basic-common-reference — 判定: 支持

**特性**：basic_common_reference<std::reference_wrapper> (P2655R3) | **page**：`utility/functional/reference wrapper/basic common reference`
**为什么引入**：common_reference of reference_wrapper and T gives a reference type (not a value) so ref-wrappers work in ranges/common_reference_with
**引用**：cppreference 本地镜像 `en/cpp/utility/functional/reference_wrapper/basic_common_reference.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/` (P2655R3)

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc `FTLC_NOCACHE=1`; clang 用 libstdc++ 16.2.0 头（`-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++`）

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | f1ff3d5c76465ee75ab543000312cf29 | `i=41 l=0 conv=1 cref_wl=1~` |
| clang 23.1.7 | 0 | 0 | f1ff3d5c76465ee75ab543000312cf29 | `i=41 l=0 conv=1 cref_wl=1~` |
| ftlc 0.5.5 | 0 | 0 | f1ff3d5c76465ee75ab543000312cf29 | `i=41 l=0 conv=1 cref_wl=1~` |


## 判定依据（支持）
- 三方 cc=0 rc=0 同输出（md5 f1ff3d5c76465ee75ab543000312cf29）；static_assert 覆盖 P2655R3 的核心：
  `common_reference_t<reference_wrapper<int>&, int&> == int&`（引用而非值）、与 long& 得 long（值）、与 reference_wrapper<long>& 得 long、const 变体得 const int&、两个 wrapper 得 reference_wrapper<int>&、common_reference_with<pair> 成立，`int& r = rw;` 隐式转换可用。
