# 12-is-sufficiently-aligned - std::is_sufficiently_aligned

**判定：DIFF**

- **feature**：std::is_sufficiently_aligned（P2897R0）
- **page**：cppreference `en/cpp/memory/is_sufficiently_aligned.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/is_sufficiently_aligned.html`
- **标准**：-std=c++26

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | fa1c53cfad89 | `1 0\n` |
| clang | 0 | 0 | fa1c53cfad89 | `1 0\n` |
| ftlc | 1 | None | - | `` |
- ftlc error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-002/12-is-sufficiently-aligned/case.cpp:4:26: error: use of undeclared identifier 'is_sufficiently_aligned'`
- **三方同输出**：false
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。

- **查重**：known #1357（C++26: std::is_sufficiently_aligned missing from <memory> (P2897R7)）— 不重提，见 dedup-search.txt / issue-draft 不新建
