# 03-header-stacktrace - <stacktrace> header

**判定：DIFF**

- **feature**：<stacktrace> header（P0881R7）
- **page**：cppreference `en/cpp/header/stacktrace.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/stacktrace.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 897316929176 | `0\n` |
| clang | 0 | 0 | 897316929176 | `0\n` |
| ftlc | 0 | 0 | b026324c6904 | `1\n` |
- **三方同输出**：false
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。

- **查重**：known #1239（ftlc <stacktrace> compiles but returns empty stub (std::stacktrace::current().size()==0)）— 不重提，见 dedup-search.txt / issue-draft 不新建
