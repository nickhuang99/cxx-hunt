# 20-iterator-counted-iterator-operator-minus-2-dup - std::counted_iterator operator-2 (default_sentinel, constexpr path)

**判定：支持**

- **feature**：std::counted_iterator operator-2 (default_sentinel, constexpr path)（P0896R4 (C++20)）
- **page**：cppreference `en/cpp/iterator/counted iterator/operator-2.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/counted iterator/operator-2.html`
- **标准**：-std=c++20 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 7828a56321a8 | `d1=-4 d2=4 eq=1\n` |
| clang | 0 | 0 | 7828a56321a8 | `d1=-4 d2=4 eq=1\n` |
| ftlc | 0 | 0 | 7828a56321a8 | `d1=-4 d2=4 eq=1\n` |
- **三方同输出**：true
- **备注**：duplicate page within batch (same as 19) — aspect: non-constexpr sized_array form (constexpr path kept in lib-027)
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-130-5g_ztupq。
