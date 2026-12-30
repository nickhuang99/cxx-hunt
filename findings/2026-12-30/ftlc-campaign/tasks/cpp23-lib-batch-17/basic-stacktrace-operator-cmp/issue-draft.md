# Issue draft — 状态: KNOWN #1239 (no new issue)

**已知 issue**: https://github.com/rysana-os/ftlc/issues/1239 — "ftlc <stacktrace> compiles but returns empty stub (std::stacktrace::current().size()==0)" [open].

本 feature `basic-stacktrace-operator-cmp` 与 #1239 同根因：比较运算符语法/语义正确（空栈 == 空栈、<=> == 0），但 ftlc `current()` 返回空 → `cur_eq=1 cmp_eq=1 size_ge1=0`（gcc/clang `nonempty=1`）。根因即 #1239 空壳。

- 最小复现: `min.cpp`（同目录）
- 规范: cppreference `en/cpp/...`（见 verdict.md）；ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 查重: `dedup-search.txt`
- 结论: 不新开 issue，作为 #1239 的 C++23 确认条目（no new issue）。
