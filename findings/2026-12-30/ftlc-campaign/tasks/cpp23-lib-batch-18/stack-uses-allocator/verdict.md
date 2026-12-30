# stack-uses-allocator — 判定: 支持

**特性**：std::uses_allocator<std::stack> | **page**：`stack/uses_allocator` | **paper**：C++11 [stack.adaptor]
**为什么引入**：为什么引入：stack 适配器的 uses_allocator 特化，忠实转发到下层容器。
**引用**：cppreference 本地镜像 `en/cpp/container/stack/uses_allocator.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; FTLC_NOCACHE=1 for ftlc; clang uses libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | ac28402742d3adf7729717d686179366 | `'ua_void=0 ua_alloc=1 ua_int=0 sz=1\n'` |
| clang 23.1.7 | 0 | 0 | ac28402742d3adf7729717d686179366 | `'ua_void=0 ua_alloc=1 ua_int=0 sz=1\n'` |
| ftlc 0.5.5 | 0 | 0 | ac28402742d3adf7729717d686179366 | `'ua_void=0 ua_alloc=1 ua_int=0 sz=1\n'` |

## 判定依据（支持）
- 三方 compile rc=0、run rc=0，stdout md5 逐字节一致（ac28402742d3adf7729717d686179366）。
