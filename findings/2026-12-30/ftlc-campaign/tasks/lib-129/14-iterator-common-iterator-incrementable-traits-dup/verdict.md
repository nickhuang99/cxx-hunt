# 14-iterator-common-iterator-incrementable-traits-dup - std::incrementable_traits<std::common_iterator> (difference_type)

**判定：支持**

- **feature**：std::incrementable_traits<std::common_iterator> (difference_type)（P0896R4 (C++20)）
- **page**：cppreference `en/cpp/iterator/common iterator/incrementable traits.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/common iterator/incrementable traits.html`
- **标准**：-std=c++20 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 79f3168fca3b | `diff=1 long=1\n` |
| clang | 0 | 0 | 79f3168fca3b | `diff=1 long=1\n` |
| ftlc | 0 | 0 | 79f3168fca3b | `diff=1 long=1\n` |
- **三方同输出**：true
- **备注**：duplicate page within batch (same as 13) — aspect: difference_type == ptrdiff_t
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-129-b93856bj。
