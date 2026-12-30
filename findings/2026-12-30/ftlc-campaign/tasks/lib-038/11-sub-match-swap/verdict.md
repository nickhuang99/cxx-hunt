# 11-sub-match-swap - std::sub_match::swap

**判定：支持**

- **feature**：std::sub_match::swap（N/A）
- **page**：cppreference `en/cpp/regex/sub_match/swap.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/regex/sub_match/swap.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 796e5178b801 | `[a][b] 1 1\n` |
| clang | 0 | 0 | 796e5178b801 | `[a][b] 1 1\n` |
| ftlc | 0 | 0 | 796e5178b801 | `[a][b] 1 1\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
