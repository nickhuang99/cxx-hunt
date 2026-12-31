# 10-time-point-operator-inc-dec-dup - std::chrono::time_point operator+= / -=

**判定：支持**

- **feature**：std::chrono::time_point operator+= / -=（P1466R3 (C++20)）
- **page**：cppreference `en/cpp/chrono/time point/operator inc dec.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/time point/operator inc dec.html`
- **标准**：-std=c++20 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 9ae0ea9e3c9c | `6\n` |
| clang | 0 | 0 | 9ae0ea9e3c9c | `6\n` |
| ftlc | 0 | 0 | 9ae0ea9e3c9c | `6\n` |
- **三方同输出**：true
- **备注**：duplicate page within batch — aspect: += and -= duration
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-122-e578ybjn。
