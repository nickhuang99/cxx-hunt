# 06-iterator-counted-iterator-counted-iterator - std::counted_iterator::counted_iterator (constructor)

**判定：支持**

- **feature**：std::counted_iterator::counted_iterator (constructor)（P0896R4 (C++20)）
- **page**：cppreference `en/cpp/iterator/counted iterator/counted iterator.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/counted iterator/counted iterator.html`
- **标准**：-std=c++20 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 7514af779def | `d=0 it=2 v=2 cit=2 cv=2\n` |
| clang | 0 | 0 | 7514af779def | `d=0 it=2 v=2 cit=2 cv=2\n` |
| ftlc | 0 | 0 | 7514af779def | `d=0 it=2 v=2 cit=2 cv=2\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-130-5g_ztupq。
