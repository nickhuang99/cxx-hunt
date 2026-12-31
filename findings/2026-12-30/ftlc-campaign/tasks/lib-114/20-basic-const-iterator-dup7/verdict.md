# 20-basic-const-iterator-dup7 - std::basic_const_iterator (common_type / const_iterator)

**判定：支持**

- **feature**：std::basic_const_iterator (common_type / const_iterator)（P2278R4 (C++23)）
- **page**：cppreference `en/cpp/iterator/basic const iterator.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/basic const iterator.html`
- **标准**：-std=c++23 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 401be239b8c9 | `5 1\n` |
| clang | 0 | 0 | 401be239b8c9 | `5 1\n` |
| ftlc | 0 | 0 | 401be239b8c9 | `5 1\n` |
- **三方同输出**：true
- **备注**：duplicate page within batch — aspect: std::const_iterator alias + common_type
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-114-bc3o4at3。
