# Issue draft — 状态: KNOWN #1239 (no new issue)

**已知 issue**: https://github.com/rysana-os/ftlc/issues/1239 — "ftlc <stacktrace> compiles but returns empty stub (std::stacktrace::current().size()==0)" [open].

本 feature `stacktrace-entry-operator-cmp` 与 #1239 同根因：空 stacktrace_entry 比较三方一致；差异仅 `*current().begin() != stacktrace_entry{}`：gcc/clang=1 ftlc=0（current() 为空，begin() 返回空 entry）。根因 #1239。

- 最小复现: `min.cpp`（同目录）
- 规范: cppreference `en/cpp/...`（见 verdict.md）；ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 查重: `dedup-search.txt`
- 结论: 不新开 issue，作为 #1239 的 C++23 确认条目（no new issue）。
