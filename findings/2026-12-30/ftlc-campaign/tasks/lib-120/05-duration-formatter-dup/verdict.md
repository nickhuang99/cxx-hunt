# 05-duration-formatter-dup - std::formatter<std::chrono::duration> (dup page)

**判定：支持**

- **feature**：std::formatter<std::chrono::duration> (dup page)（P1361R2 / P2592R3）
- **page**：cppreference `en/cpp/chrono/duration/formatter.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/duration/formatter.html`
- **标准**：-std=c++20 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 5eab587b20c2 | `01:01:01\n` |
| clang | 0 | 0 | 5eab587b20c2 | `01:01:01\n` |
| ftlc | 0 | 0 | 5eab587b20c2 | `01:01:01\n` |
- **三方同输出**：true
- **备注**：duplicate page within batch — aspect: %H:%M:%S spec
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-120-f_gc573d。
