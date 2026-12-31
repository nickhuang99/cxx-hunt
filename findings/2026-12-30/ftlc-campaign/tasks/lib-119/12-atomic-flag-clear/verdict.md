# 12-atomic-flag-clear - std::atomic_flag_clear, std::atomic_flag_clear_explicit

**判定：支持**

- **feature**：std::atomic_flag_clear, std::atomic_flag_clear_explicit（N3337 (C++11)）
- **page**：cppreference `en/cpp/atomic/atomic flag clear.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/atomic/atomic flag clear.html`
- **标准**：-std=c++20 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 897316929176 | `0\n` |
| clang | 0 | 0 | 897316929176 | `0\n` |
| ftlc | 0 | 0 | 897316929176 | `0\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-119-ah1demyj。
