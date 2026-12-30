# 06-ranges-min-max-result-b - std::ranges::min_max_result (duplicate page occurrence)

**判定：支持**

- **feature**：std::ranges::min_max_result (duplicate page occurrence)（P0896R4）
- **page**：cppreference `en/cpp/algorithm/ranges/return_types/min_max_result.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/return_types/min_max_result.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | c7999ebedc21 | `3 9\n3 9\n2 5\n1 7 1 2\n3 8\n` |
| clang | 0 | 0 | c7999ebedc21 | `3 9\n3 9\n2 5\n1 7 1 2\n3 8\n` |
| ftlc | 0 | 0 | c7999ebedc21 | `3 9\n3 9\n2 5\n1 7 1 2\n3 8\n` |
- **三方同输出**：true
- **备注**：DUPLICATE of 05-ranges-min-max-result (page listed twice in batch matrix)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
