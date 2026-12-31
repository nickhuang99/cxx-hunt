# 02-io-basic-stringstream-view - std::basic_stringstream::view

**判定：支持**

- **feature**：std::basic_stringstream::view（P1206R7 (C++20)）
- **page**：cppreference `en/cpp/io/basic stringstream/view.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic stringstream/view.html`
- **标准**：-std=c++20 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | c81c981580af | `size=7 first=h\n` |
| clang | 0 | 0 | c81c981580af | `size=7 first=h\n` |
| ftlc | 0 | 0 | c81c981580af | `size=7 first=h\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-129-b93856bj。
