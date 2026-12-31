# 09-iterator-counted-iterator-iterator-traits - std::iterator_traits<std::counted_iterator>

**判定：支持**

- **feature**：std::iterator_traits<std::counted_iterator>（P0896R4 (C++20)）
- **page**：cppreference `en/cpp/iterator/counted iterator/iterator traits.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/counted iterator/iterator traits.html`
- **标准**：-std=c++20 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 6ce7262dcb5f | `value=1 diff=1 ptr=1\n` |
| clang | 0 | 0 | 6ce7262dcb5f | `value=1 diff=1 ptr=1\n` |
| ftlc | 0 | 0 | 6ce7262dcb5f | `value=1 diff=1 ptr=1\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-130-5g_ztupq。
