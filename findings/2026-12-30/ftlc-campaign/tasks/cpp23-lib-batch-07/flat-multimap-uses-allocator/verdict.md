# flat-multimap-uses-allocator — 判定: DIFF

**特性**：std::uses_allocator（container/flat_multimap/uses_allocator）｜ **paper**：P0429R9｜ cppreference: `cppreference en/cpp/container/flat_multimap/uses_allocator.html; draft [flat.multimap.defn] (flat.multimap.html)`。
**为什么引入**：transparent std::uses_allocator specialization for flat_multimap: uses allocator iff its underlying containers do。
**用例（穿透性）**：std::uses_allocator<flat_multimap<int,int>, std::allocator<int>>::value and the same for flat_map/flat_set/flat_multiset (min/min.cpp)。

**三方实测**（`-std=c++23 -O0`；完整输出见 result.txt，命令见 cmd.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 36fe97644469d3a3e9ffb21bf17b90d0 |
| clang 23.1.7 (gcc16 headers) | 0 | 0 | 36fe97644469d3a3e9ffb21bf17b90d0 |
| ftlc 0.5.5 (FTLC_NOCACHE=1) | 0 | 0 | b58f4d9aa401d2223d3642a3ac89aa71 |

**备注**：DIFF: gcc/clang print 1, ftlc prints 0 (cc=0 all three, run_rc ftlc=1 because main returns the trait value). ftlc has no `uses_allocator` partial specialization for any flat_* type (alloc_containers.hpp only specializes tuple/stack/queue/priority_queue/promise; flat containers have no allocator_type member -> __ftl_uses_alloc=false). issue-draft.md + dedup-search.txt + min/min.cpp.
**判定：DIFF**

DIFF 附：`min/min.cpp`（最小复现，三方输出 1/1/0 对照见 result.txt 末尾）、`dedup-search.txt`（查重：快照 1274 issues 无重复）、`issue-draft.md`（HP 复核后才提）。
