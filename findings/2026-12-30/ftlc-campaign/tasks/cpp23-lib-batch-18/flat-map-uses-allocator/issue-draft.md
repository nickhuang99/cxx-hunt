# Issue draft — 状态: KNOWN #1361 (no new issue)

**已知 issue**: https://github.com/rysana-os/ftlc/issues/1361 — "C++23: std::uses_allocator<flat_*<...>, Alloc> is false (no specialization for flat containers)" [open, created 2026-12-30T06:14:14Z].

本 feature `flat_map/uses_allocator` 与 #1361 同根因：ftlc 的 `uses_allocator` 特化（源码 `/tmp/rysana-os-ftlc-04df8fc/src/rt/prelude/alloc_containers.hpp:22-25`）只覆盖
`stack` / `queue` / `priority_queue` / `tuple` / `promise`，缺 `flat_map` / `flat_multimap` / `flat_set` / `flat_multiset` 的透传特化，
导致 `std::uses_allocator<std::flat_map<int,int>, std::allocator<int>>::value` 为 0（应为 1）。

- 最小复现: 同目录 `min.cpp`：gcc 16.2.0 / clang 23.1.7（gcc16 头）输出 `void=0 alloc=1`；ftlc 0.5.5 输出 `void=0 alloc=0`。
- case.cpp 里用 `static_assert(uses_allocator<flat_map<int,int>, std::allocator<int>>::value == true)` 时 ftlc cc=1 `error: static assertion failed`（行 5）。
- 规范: P0429R9 / cppreference `en/cpp/container/flat_map/uses_allocator.html`（示例 static_assert 明确要求 true）；ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`。
- 查重: 同目录 `dedup-search.txt`（GitHub search `uses_allocator+flat_map` → 仅 #1361）。
- 结论: 不新开 issue（known #1361, no new issue），作为该 issue 的 C++23 batch-18 实测确认条目。
