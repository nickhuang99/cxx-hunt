# 01-header-string-view - <string_view> header

**判定：支持**

- **feature**：<string_view> header（P0220R1）
- **page**：cppreference `en/cpp/header/string view.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/string view.html`
- **标准**：-std=c++17

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | e2aa6b1aaa81 | `size=5 sub=hel\n` |
| clang | 0 | 0 | e2aa6b1aaa81 | `size=5 sub=hel\n` |
| ftlc | 0 | 0 | e2aa6b1aaa81 | `size=5 sub=hel\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang (brief: 23.1.8; binary reports 22.1.8) / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
