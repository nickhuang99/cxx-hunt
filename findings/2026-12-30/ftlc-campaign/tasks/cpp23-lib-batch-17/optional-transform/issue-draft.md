# Issue draft — 状态: KNOWN #1048 (no new issue)

**已知 issue**: https://github.com/rysana-os/ftlc/issues/1048 — "C++23: optional monadic operations reject valid cv/ref fallbacks and accept invalid result type" [open].

本 feature `optional-transform` 与 #1048 同根因：`transform` 正向路径三方一致；负例 `o.transform([](int& x)->int& {return x;})` gcc/clang cc=1（union member reference），ftlc cc=0 输出 42（#1048 第 3 条）。

- 最小复现: `min.cpp`（同目录）
- 规范: cppreference `en/cpp/...`（见 verdict.md）；ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 查重: `dedup-search.txt`
- 结论: 不新开 issue，作为 #1048 的 C++23 确认条目（no new issue）。
