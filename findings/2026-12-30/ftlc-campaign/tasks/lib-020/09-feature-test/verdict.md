# 09-feature-test - feature-testing (__has_cpp_attribute, feature-test macros in C++20)

**判定：支持**

- **feature**：feature-testing (__has_cpp_attribute, feature-test macros in C++20)（N/A）
- **page**：cppreference `en/cpp/feature_test.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/feature_test.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 67fca6113a06 | `flags=127\n` |
| clang | 0 | 0 | 67fca6113a06 | `flags=127\n` |
| ftlc | 0 | 0 | 67fca6113a06 | `flags=127\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
