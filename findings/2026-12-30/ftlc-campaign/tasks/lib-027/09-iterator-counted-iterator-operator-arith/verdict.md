# 09-iterator-counted-iterator-operator-arith - std::counted_iterator operator++/--/+=/-=

**判定：支持**

- **feature**：std::counted_iterator operator++/--/+=/-=（P0896R4）
- **page**：cppreference `en/cpp/iterator/counted iterator/operator arith.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/counted iterator/operator arith.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 2d5d962fb5bf | `v=3 c=3 old=2\n` |
| clang | 0 | 0 | 2d5d962fb5bf | `v=3 c=3 old=2\n` |
| ftlc | 0 | 0 | 2d5d962fb5bf | `v=3 c=3 old=2\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
