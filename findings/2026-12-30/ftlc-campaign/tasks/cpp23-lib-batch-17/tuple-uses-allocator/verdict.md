# tuple-uses-allocator — 判定: 支持

**特性**：std::uses_allocator<std::tuple> (P2165R4 (orig C++11 [tuple.helper])) | **page**：`utility/tuple/uses allocator`
**为什么引入**：unconditional uses_allocator specialization so uses-allocator construction treats tuples as supporting allocators
**引用**：cppreference 本地镜像 `en/cpp/utility/tuple/uses_allocator.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/` (P2165R4 (orig C++11 [tuple.helper]))

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc `FTLC_NOCACHE=1`; clang 用 libstdc++ 16.2.0 头（`-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++`）

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 0748dff3d1c0bf2d6e12d6fb92c1b8fd | `tuple=1 int=0 pair=0~` |
| clang 23.1.7 | 0 | 0 | 0748dff3d1c0bf2d6e12d6fb92c1b8fd | `tuple=1 int=0 pair=0~` |
| ftlc 0.5.5 | 0 | 0 | 0748dff3d1c0bf2d6e12d6fb92c1b8fd | `tuple=1 int=0 pair=0~` |


## 判定依据（支持）
- 三方 cc=0 rc=0 同输出（md5 0748dff3d1c0bf2d6e12d6fb92c1b8fd）；`uses_allocator<tuple<...>, Alloc>` 对任意 Alloc 为 true（含空 tuple、allocator<void>）、int 与 pair 为 false。
