# 14-named-req-basic-formatter - BasicFormatter named requirement

**判定：支持**

- **feature**：BasicFormatter named requirement（P0645R10 (C++20)）
- **page**：cppreference `en/cpp/named req/BasicFormatter.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/named req/BasicFormatter.html`
- **标准**：-std=c++20 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 9a940c5d4b2e | `s=[   42] len=5\n` |
| clang | 0 | 0 | 9a940c5d4b2e | `s=[   42] len=5\n` |
| ftlc | 0 | 0 | 9a940c5d4b2e | `s=[   42] len=5\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-131-o92oi9x5。
