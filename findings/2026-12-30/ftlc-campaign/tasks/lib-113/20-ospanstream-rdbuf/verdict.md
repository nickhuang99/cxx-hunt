# 20-ospanstream-rdbuf - std::basic_ospanstream::rdbuf

**判定：支持**

- **feature**：std::basic_ospanstream::rdbuf（P0448R4 (C++23)）
- **page**：cppreference `en/cpp/io/basic ospanstream/rdbuf.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic ospanstream/rdbuf.html`
- **标准**：-std=c++23 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | c5851b60f9c2 | `1 3 98\n` |
| clang | 0 | 0 | c5851b60f9c2 | `1 3 98\n` |
| ftlc | 0 | 0 | c5851b60f9c2 | `1 3 98\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-113-pz0j6poc。
