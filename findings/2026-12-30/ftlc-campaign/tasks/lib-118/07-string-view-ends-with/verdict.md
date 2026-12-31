# 07-string-view-ends-with - std::basic_string_view::ends_with

**判定：支持**

- **feature**：std::basic_string_view::ends_with（P0457R2 (C++20)）
- **page**：cppreference `en/cpp/string/basic string view/ends with.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic string view/ends with.html`
- **标准**：-std=c++23 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 3ca38348b7d7 | `1 1 0\n` |
| clang | 0 | 0 | 3ca38348b7d7 | `1 1 0\n` |
| ftlc | 0 | 0 | 3ca38348b7d7 | `1 1 0\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-118-ori8e859。
