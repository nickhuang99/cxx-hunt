# 02-header-charconv - Standard library header <charconv>

**判定：支持**

- **feature**：Standard library header <charconv>（P0067R5 (C++17)）
- **page**：cppreference `en/cpp/header/charconv.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/charconv.html`
- **标准**：-std=c++23 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 20eae530f967 | `int=12345 back=12345 ok=1\n` |
| clang | 0 | 0 | 20eae530f967 | `int=12345 back=12345 ok=1\n` |
| ftlc | 0 | 0 | 20eae530f967 | `int=12345 back=12345 ok=1\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-113-pz0j6poc。
