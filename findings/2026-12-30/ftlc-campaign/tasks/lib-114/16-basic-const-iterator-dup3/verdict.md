# 16-basic-const-iterator-dup3 - std::basic_const_iterator (comparisons)

**判定：支持**

- **feature**：std::basic_const_iterator (comparisons)（P2278R4 (C++23)）
- **page**：cppreference `en/cpp/iterator/basic const iterator.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/basic const iterator.html`
- **标准**：-std=c++23 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | ca2b5716c136 | `1 1 1\n` |
| clang | 0 | 0 | ca2b5716c136 | `1 1 1\n` |
| ftlc | 0 | 0 | ca2b5716c136 | `1 1 1\n` |
- **三方同输出**：true
- **备注**：duplicate page within batch — aspect: comparison with base iterator
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-114-bc3o4at3。
