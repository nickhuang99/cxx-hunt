# 17-iterator-counted-iterator-operator-plus - std::counted_iterator operator+ (n + it)

**判定：支持**

- **feature**：std::counted_iterator operator+ (n + it)（P0896R4 (C++20)）
- **page**：cppreference `en/cpp/iterator/counted iterator/operator+.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/counted iterator/operator+.html`
- **标准**：-std=c++20 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | e1c75e5afb27 | `j=30 jc=2 k=40 kc=1\n` |
| clang | 0 | 0 | e1c75e5afb27 | `j=30 jc=2 k=40 kc=1\n` |
| ftlc | 0 | 0 | e1c75e5afb27 | `j=30 jc=2 k=40 kc=1\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-130-5g_ztupq。
