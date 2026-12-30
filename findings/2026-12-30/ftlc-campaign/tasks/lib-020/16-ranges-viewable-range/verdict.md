# 16-ranges-viewable-range - std::ranges::viewable_range

**判定：DIFF**

- **feature**：std::ranges::viewable_range（P0896R4）
- **page**：cppreference `en/cpp/ranges/viewable_range.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/viewable_range.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 78f3f2447f9c | `lv=1 rv=1 const_lv=1 plainrange=0 sv=1 emptyview=1 arr_lv=1\nhalf movable=0 movec=1 view=0 viewable=0\n` |
| clang | 0 | 0 | 78f3f2447f9c | `lv=1 rv=1 const_lv=1 plainrange=0 sv=1 emptyview=1 arr_lv=1\nhalf movable=0 movec=1 view=0 viewable=0\n` |
| ftlc | 0 | 0 | 1f77482d3b1f | `lv=1 rv=1 const_lv=1 plainrange=0 sv=1 emptyview=1 arr_lv=1\nhalf movable=0 movec=1 view=1 viewable=1\n` |
- **三方同输出**：false
- **备注**：known #1421 (C++23: view concept omits movable, enable_view accepts a private view_base) — same root cause at -std=c++20: ftlc view=1/viewable=1 for a view_base type with movable=false
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
