# 19-local-info-operator-ltlt - std::chrono::operator<<(local_info)

**判定：DIFF**

- **feature**：std::chrono::operator<<(local_info)（P1367R0 (C++20)）
- **page**：cppreference `en/cpp/chrono/local info/operator ltlt.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/local info/operator ltlt.html`
- **标准**：-std=c++20 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | e6405bef635b | `[[1970-01-01 00:00:00,1970-01-01 00:00:00,00:00:00,0min,]]\n` |
| clang | 0 | 0 | e6405bef635b | `[[1970-01-01 00:00:00,1970-01-01 00:00:00,00:00:00,0min,]]\n` |
| ftlc | 1 | None | - | `` |
- ftlc error: `/home/nick/workspace/01a2cbce-af76-7301-80f7-88d4a6099b27/findings/2026-12-30/ftlc-campaign/tasks/lib-120/19-local-info-operator-ltlt/case.cpp:6:27: error: invalid operands 'std::ostringstream' and 'std::chrono::local_info' to binary 'opera`
- **三方同输出**：false
- **DIFF 证据**：`repro_min.cpp`、`dedup-search.txt`、`issue-draft.md`（同目录）
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-120-f_gc573d。
