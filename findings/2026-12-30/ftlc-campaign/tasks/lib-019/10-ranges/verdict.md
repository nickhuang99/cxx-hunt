# 10-ranges - <ranges> overview (views::filter/transform/iota/take pipe syntax, ranges::distance/size/begin, subrange)

**判定：支持**

- **feature**：<ranges> overview (views::filter/transform/iota/take pipe syntax, ranges::distance/size/begin, subrange)（P0896R4）
- **page**：cppreference `en/cpp/ranges.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | d3b88637d9a4 | `0 4 16 sum=20\n3 5 3\n1 2\n3\n17\n` |
| clang | 0 | 0 | d3b88637d9a4 | `0 4 16 sum=20\n3 5 3\n1 2\n3\n17\n` |
| ftlc | 0 | 0 | d3b88637d9a4 | `0 4 16 sum=20\n3 5 3\n1 2\n3\n17\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
