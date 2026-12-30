# Issue draft — 状态: KNOWN #1048 (no new issue)

**已知 issue**: https://github.com/rysana-os/ftlc/issues/1048 — "C++23: optional monadic operations reject valid cv/ref fallbacks and accept invalid result type" [open].

本 feature `optional-and-then` 与 #1048 同根因：`and_then` 正向 4 重载 + 链式三方一致；负例 `o.and_then([](int x){return x;})` gcc/clang cc=1（static_assert must return optional），ftlc cc=0 打印 42（#1048 第 2 条）。

- 最小复现: `min.cpp`（同目录）
- 规范: cppreference `en/cpp/...`（见 verdict.md）；ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 查重: `dedup-search.txt`
- 结论: 不新开 issue，作为 #1048 的 C++23 确认条目（no new issue）。
