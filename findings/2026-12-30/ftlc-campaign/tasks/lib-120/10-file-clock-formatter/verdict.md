# 10-file-clock-formatter - std::formatter<std::chrono::file_time>

**判定：DIFF**

- **feature**：std::formatter<std::chrono::file_time>（P1361R2 / P2592R3）
- **page**：cppreference `en/cpp/chrono/file clock/formatter.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/file clock/formatter.html`
- **标准**：-std=c++20 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 2be3deb25e2f | `2174-01-01\n` |
| clang | 0 | 0 | 2be3deb25e2f | `2174-01-01\n` |
| ftlc | 0 | 0 | 24961e26c00c | `1970-01-01\n` |
- **三方同输出**：false
- **DIFF 证据**：`repro_min.cpp`、`dedup-search.txt`、`issue-draft.md`（同目录）
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-120-f_gc573d。
