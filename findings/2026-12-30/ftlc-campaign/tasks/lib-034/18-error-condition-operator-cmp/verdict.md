# 18-error-condition-operator-cmp - std::error_condition operator==

**判定：支持**

- **feature**：std::error_condition operator==（P1614R2）
- **page**：cppreference `en/cpp/error/error_condition/operator_cmp.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/error/error_condition/operator_cmp.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | ca2b5716c136 | `1 1 1\n` |
| clang | 0 | 0 | ca2b5716c136 | `1 1 1\n` |
| ftlc | 0 | 0 | ca2b5716c136 | `1 1 1\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
