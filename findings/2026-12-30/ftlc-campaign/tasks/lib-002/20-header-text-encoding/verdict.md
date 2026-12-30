# 20-header-text-encoding - <text_encoding> header

**判定：DIFF**

- **feature**：<text_encoding> header（P1885R12）
- **page**：cppreference `en/cpp/header/text_encoding.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/text_encoding.html`
- **标准**：-std=c++26

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 48e3b7986403 | `106\n` |
| clang | 0 | 0 | 48e3b7986403 | `106\n` |
| ftlc | 1 | None | - | `` |
- ftlc error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-002/20-header-text-encoding/case.cpp:3:33: error: use of undeclared identifier 'text_encoding'`
- **三方同输出**：false
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。

- **查重**：known #1339（C++26: <text_encoding> / std::text_encoding missing）— 不重提，见 dedup-search.txt / issue-draft 不新建
