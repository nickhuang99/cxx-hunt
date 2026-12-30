# Issue draft — 状态: KNOWN #1400 (no new issue)

**已知 issue**: https://github.com/rysana-os/ftlc/issues/1400 — "C++23: std::formatter / std::formattable for the container adaptors (std::queue/stack/priority_queue) missing (P2286R8)" [open].

本 feature `formatter<std::priority_queue>` 与该 issue 同根因：ftlc 只定义了主模板 `formatter<T>`（`src/rt/prelude/format.hpp:418`），没有 `formatter<std::priority_queue<...>>` 特化；`__ftl_fmt_cmpd` 走 `tuple_size<T>` 路径 → `incomplete type 'std::tuple_size<std::priority_queue<int, std::vector<int>>>'`；`std::formattable<std::priority_queue<int>,char>` 也是 false。

- 最小复现: `min.cpp`（gcc/clang cc=0 输出 `[3, 1, 2]`，ftlc cc=1）
- 规范: cppreference `en/cpp/container/priority_queue/formatter.html`; P2286R8 [priqueue.formatter]
- 查重: `dedup-search.txt`
- 结论: 不新开 issue，作为 #1400 的 C++23 priority_queue 确认条目（no new issue）。
