# 07-algorithm-all-any-none-of - std::all_of / any_of / none_of

**判定：支持**

- **feature**：std::all_of / any_of / none_of（N3337）
- **page**：cppreference `en/cpp/algorithm/all any none of.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/all any none of.html`
- **标准**：-std=c++11

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 49d0b5827d91 | `all=1 any=1 none=1\n` |
| clang | 0 | 0 | 49d0b5827d91 | `all=1 any=1 none=1\n` |
| ftlc | 0 | 0 | 49d0b5827d91 | `all=1 any=1 none=1\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang (brief: 23.1.8; binary reports 22.1.8) / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
