# 17-boolean-testable - boolean-testable

**判定：支持**

- **feature**：boolean-testable（P0898R3 (C++20)）
- **page**：cppreference `en/cpp/concepts/boolean-testable.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/concepts/boolean-testable.html`
- **标准**：-std=c++20 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 4439a7a296ee | `1 1\n` |
| clang | 0 | 0 | 4439a7a296ee | `1 1\n` |
| ftlc | 0 | 0 | 4439a7a296ee | `1 1\n` |
- **三方同输出**：true
- **备注**：boolean_testable is exposition-only (not in std) — case exercises convertible_to<bool> as the user-facing equivalent; 3-way identical
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-124-z7h8vcd7。
