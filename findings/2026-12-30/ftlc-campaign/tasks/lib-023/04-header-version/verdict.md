# 04-header-version - header/version

**判定：支持**

- **feature**：header/version（P0092R1）
- **page**：cppreference `en/cpp/header/version.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/version.html`
- **标准**：-std=c++20 -O0（三方一律）

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 3398655c26a5 | `present=20\nstdc=0\n` |
| clang | 0 | 0 | 3398655c26a5 | `present=20\nstdc=0\n` |
| ftlc | 0 | 0 | 3398655c26a5 | `present=20\nstdc=0\n` |
- **三方同输出**：true
- **备注**：<version>: presence of the 20 C++20 __cpp_lib_* feature-test macros (not their values; value gaps are known #701, __cplusplus=202302 under -std=c++20 is known #1619).
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
