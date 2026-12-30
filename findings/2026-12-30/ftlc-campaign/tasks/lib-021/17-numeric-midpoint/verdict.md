# 17-numeric-midpoint - std::midpoint

**判定：支持**

- **feature**：std::midpoint（P0811R3）
- **page**：cppreference `en/cpp/numeric/midpoint.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/midpoint.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | b2ef5a21d410 | `3 1 3 2.00\n2147483647 1073741824\n2\n` |
| clang | 0 | 0 | b2ef5a21d410 | `3 1 3 2.00\n2147483647 1073741824\n2\n` |
| ftlc | 0 | 0 | b2ef5a21d410 | `3 1 3 2.00\n2147483647 1073741824\n2\n` |
- **三方同输出**：true
- **备注**：int/long/pointer/float midpoint; no overflow at INT_MAX with INT_MAX-1
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
