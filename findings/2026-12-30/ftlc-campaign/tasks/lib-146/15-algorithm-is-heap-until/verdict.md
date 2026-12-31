# 15-algorithm-is-heap-until - std::is_heap_until

**判定：支持**

- **feature**：std::is_heap_until（N3337）
- **page**：cppreference `en/cpp/algorithm/is heap until.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/is heap until.html`
- **标准**：-std=c++11

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | ea819e2450e4 | `until=3\n` |
| clang | 0 | 0 | ea819e2450e4 | `until=3\n` |
| ftlc | 0 | 0 | ea819e2450e4 | `until=3\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang (brief: 23.1.8; binary reports 22.1.8) / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
