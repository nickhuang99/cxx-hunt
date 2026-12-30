# Issue draft — 状态: KNOWN #1400 (no new issue)

**已知 issue**: https://github.com/rysana-os/ftlc/issues/1400.

`std::formattable<std::priority_queue<int>, char>` 在 ftlc 为 0，gcc/clang 为 1，根因同上（缺 container adaptor 的 formatter 特化）。补充说明三点：
- `is_default_constructible_v<std::formatter<std::priority_queue<int>,char>>` 三方都是 1（属 known #334 的范围：主模板 formatter 无条件可默认构造，非本条新增）。
- 最小复现: `min.cpp`（ftlc `formattable=0`；gcc/clang `formattable=1`）
- 规范: cppreference `en/cpp/container/priority_queue/formatter.html`; P2286R8
- 查重: `dedup-search.txt` → KNOWN #1400, no new issue.
