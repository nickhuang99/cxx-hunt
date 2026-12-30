# Issue draft — 状态: KNOWN #1251 (no new issue)

**已知 issue**: https://github.com/rysana-os/ftlc/issues/1251 — "C++23 P2693R1: std::format("{}", std::stacktrace) fails to compile in ftlc (incomplete type std::tuple_size<std::stacktrace_entry>)" [open].

本 feature `stacktrace-entry-formatter` 与 #1251 同根因：`formatter<std::stacktrace_entry>` 缺失：`std::format("{}", e)` 与 `{:>60}` 在 ftlc 编译失败 `incomplete type 'std::tuple_size<stacktrace_entry>'`，gcc/clang cc=0 且输出等于 std::to_string(e)。

- 最小复现: `min.cpp`（同目录）
- 规范: cppreference `en/cpp/...`（见 verdict.md）；ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 查重: `dedup-search.txt`
- 结论: 不新开 issue，作为 #1251 的 C++23 确认条目（no new issue）。
