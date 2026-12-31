# 14-header-stacktrace - Standard library header <stacktrace>

**判定：DIFF**

- **feature**：Standard library header <stacktrace>（P0881R7 (C++23)）
- **page**：cppreference `en/cpp/header/stacktrace.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/stacktrace.html`
- **标准**：-std=c++23 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | f2eb3ac0d3a7 | `macro=202011 size=0\n` |
| clang | 0 | 0 | f2eb3ac0d3a7 | `macro=202011 size=0\n` |
| ftlc | 0 | 0 | 40322a2b6bbc | `no-macro size=0\n` |
- **三方同输出**：false
- **DIFF 证据**：`repro_min.cpp`、`dedup-search.txt`、`issue-draft.md`（同目录）
- **备注**：ftlc 不定义 __cpp_lib_stacktrace（gcc/clang=202011）→ FTM 家族 known #701；gcc 链接 std::stacktrace::current() 需 libbacktrace（本机 gcc 安装未带）故只测宏
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-113-pz0j6poc。
