# Issue draft — 状态: KNOWN #1048 (no new issue)

**已知 issue**: https://github.com/rysana-os/ftlc/issues/1048 — "C++23: optional monadic operations reject valid cv/ref fallbacks and accept invalid result type" [open].

本 feature `optional-or-else` 与 #1048 同根因：`or_else` 正向三方一致；负差异：`o.or_else([&]() -> std::optional<int>& {...})` gcc/clang 接受并打印 42，ftlc 拒绝（no matching member function for 'or_else'）。#1048 第 1 条。

- 最小复现: `min.cpp`（同目录）
- 规范: cppreference `en/cpp/...`（见 verdict.md）；ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 查重: `dedup-search.txt`
- 结论: 不新开 issue，作为 #1048 的 C++23 确认条目（no new issue）。
