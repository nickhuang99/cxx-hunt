# 08-feature-test - feature testing (__has_include / __has_cpp_attribute / __has_builtin)

**判定：支持**

- **feature**：feature testing (__has_include / __has_cpp_attribute / __has_builtin)（P0098R0）
- **page**：cppreference `en/cpp/feature_test.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/feature_test.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 939f283bb7c6 | `has_include_version=1\nhas_include_coroutine=1\nhas_nodiscard=1\nhas_deprecated=1\nunknown_attr=0\nlib_concepts=1\n` |
| clang | 0 | 0 | 939f283bb7c6 | `has_include_version=1\nhas_include_coroutine=1\nhas_nodiscard=1\nhas_deprecated=1\nunknown_attr=0\nlib_concepts=1\n` |
| ftlc | 0 | 0 | 939f283bb7c6 | `has_include_version=1\nhas_include_coroutine=1\nhas_nodiscard=1\nhas_deprecated=1\nunknown_attr=0\nlib_concepts=1\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
