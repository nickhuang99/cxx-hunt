# 05-iterator-counted-iterator-base - std::counted_iterator::base

**判定：支持**

- **feature**：std::counted_iterator::base（P0896R4）
- **page**：cppreference `en/cpp/iterator/counted iterator/base.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/counted iterator/base.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 0d98281dad15 | `baseoff=1 val=2\n` |
| clang | 0 | 0 | 0d98281dad15 | `baseoff=1 val=2\n` |
| ftlc | 0 | 0 | 0d98281dad15 | `baseoff=1 val=2\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
