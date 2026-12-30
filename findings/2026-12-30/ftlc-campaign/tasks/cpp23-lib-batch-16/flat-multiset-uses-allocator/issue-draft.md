# Issue draft — 状态: KNOWN #1361 (no new issue)

**已知 issue**: https://github.com/rysana-os/ftlc/issues/1361 — "C++23: std::uses_allocator<flat_*<...>, Alloc> is false (no specialization for flat containers)" [open].

本 feature `std::uses_allocator<std::flat_multiset<int>, std::allocator<int>>::value` 在 ftlc 为 0、gcc/clang 为 1（`void` 形态三方都是 0），与 #1361 同根因：flat_* 容器无 `allocator_type` 成员，`alloc_containers.hpp` 只特化 tuple/stack/queue/priority_queue/promise。

- 最小复现: `min.cpp`（ftlc 输出 `0`；gcc/clang 输出 `1`）
- 规范: cppreference `en/cpp/container/flat_multiset/uses_allocator.html`; P1222R4
- 查重: `dedup-search.txt` → KNOWN #1361, no new issue.
