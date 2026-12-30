# flat-set-uses-allocator — 判定: DIFF

**特性**：std::uses_allocator<std::flat_set> (P1222R4) | **page**：`container/flat set/uses allocator`
**为什么引入**：transparent uses_allocator specialization: true iff underlying KeyContainer uses the allocator.
**引用**：cppreference 本地镜像 `en/cpp/container/flat_set/uses_allocator.html` ; ISO 草案 /tmp 本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/` (P1222R4)

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc `FTLC_NOCACHE=1`; clang 用 libstdc++ 16.2.0 头（`-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++ -lm`）

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 3e80c93f287f6a659c6e0de0e014685b | `alloc=1 void=0~` |
| clang 23.1.7 | 0 | 0 | 3e80c93f287f6a659c6e0de0e014685b | `alloc=1 void=0~` |
| ftlc 0.5.5 | 0 | 0 | def30fcc1aae8d72e462f258c0f6ac70 | `alloc=0 void=0~` |

## 判定依据（DIFF）
- uses_allocator<std::flat_set<int>, std::allocator<int>>::value gcc/clang=1 ftlc=0（void=0 三方一致）。**known #1361**（HP 已提：flat_* 无 uses_allocator 特化；根因 flat_* 无 allocator_type 成员、alloc_containers.hpp 只特化 tuple/stack/queue/priority_queue/promise）。no new issue.
- 最小复现 / 查重 / issue-draft: 同目录 min.cpp, dedup-search.txt, issue-draft.md

