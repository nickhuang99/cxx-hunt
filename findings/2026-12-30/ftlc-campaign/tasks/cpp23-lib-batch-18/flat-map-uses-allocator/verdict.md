# flat-map-uses-allocator — 判定: DIFF

**特性**：std::uses_allocator<std::flat_map> | **page**：`flat_map/uses_allocator` | **paper**：P0429R9
**为什么引入**：为什么引入：flat_map 是 allocator-aware 容器适配器，uses_allocator 特化 iff 下层容器 uses_allocator。
**引用**：cppreference 本地镜像 `en/cpp/container/flat_map/uses_allocator.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; FTLC_NOCACHE=1 for ftlc; clang uses libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | ac28402742d3adf7729717d686179366 | `'ua_void=0 ua_alloc=1 ua_int=0 sz=1\n'` |
| clang 23.1.7 | 0 | 0 | ac28402742d3adf7729717d686179366 | `'ua_void=0 ua_alloc=1 ua_int=0 sz=1\n'` |
| ftlc 0.5.5 | 1 | None | None | `''` |

## 判定依据（DIFF）
- gcc 16.2.0 / clang 23.1.7 compile rc=0，ftlc compile rc=1（`case.cpp:5:1: error: static assertion failed`）。
- 根因：ftlc 的 `uses_allocator` 特化只覆盖 stack/queue/priority_queue/tuple/promise（`src/rt/prelude/alloc_containers.hpp:22-25`），缺 flat_map/flat_multimap/flat_set/flat_multiset 特化（`std::uses_allocator<std::flat_map<int,int>, std::allocator<int>>::value` 应为 true）。
- 标准依据：P0429R9 / [flat.map.overview] 与 cppreference `en/cpp/container/flat_map/uses_allocator.html`（示例 static_assert 明确要求 value==true）。
- 查重：GitHub issue #1361（open，2026-12-30 06:14:14Z，标题 `C++23: std::uses_allocator<flat_*<...>, Alloc> is false (no specialization for flat containers)`）同根因 → **known #1361, no new issue**。
- 最小复现：同目录 `min.cpp`（gcc/clang `void=0 alloc=1`，ftlc `void=0 alloc=0`）。
