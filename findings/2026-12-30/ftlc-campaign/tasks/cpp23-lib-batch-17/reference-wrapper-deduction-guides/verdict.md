# reference-wrapper-deduction-guides — 判定: 支持

**特性**：reference_wrapper deduction guide (LWG 2993 (C++17 guide, kept in C++23)) | **page**：`utility/functional/reference wrapper/deduction guides`
**为什么引入**：CTAD for reference_wrapper<T> from T& (LWG 2993 added the guide after the ctor it compensated was removed)
**引用**：cppreference 本地镜像 `en/cpp/utility/functional/reference_wrapper/deduction_guides.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/` (LWG 2993 (C++17 guide, kept in C++23))

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc `FTLC_NOCACHE=1`; clang 用 libstdc++ 16.2.0 头（`-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++`）

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | f2f1d628741c3795eb1c78f6e5b67696 | `x=7 cx=6 same=1~nc_ok=1~` |
| clang 23.1.7 | 0 | 0 | f2f1d628741c3795eb1c78f6e5b67696 | `x=7 cx=6 same=1~nc_ok=1~` |
| ftlc 0.5.5 | 0 | 0 | f2f1d628741c3795eb1c78f6e5b67696 | `x=7 cx=6 same=1~nc_ok=1~` |


## 判定依据（支持）
- 三方 cc=0 rc=0 同输出（md5 f2f1d628741c3795eb1c78f6e5b67696）；CTAD `reference_wrapper rw(x) -> reference_wrapper<int>`、`const int` → `reference_wrapper<const int>`、拷贝构造仍为 wrapper、trivially_copyable、非可拷贝对象也可绑定。
