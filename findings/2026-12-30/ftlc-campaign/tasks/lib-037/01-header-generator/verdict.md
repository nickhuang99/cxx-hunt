# 01-header-generator - <generator> header (std::generator)

**判定：DIFF**

- **feature**：<generator> header (std::generator)（P2502R2）
- **page**：cppreference `en/cpp/header/generator.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/generator.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 0 | 0 | 6d7fce9fee47 | `3\n` |
- gcc error: `/home/nick/workspace/01a2c6a1-64a8-75d2-a081-e8a6449cd367/findings/2026-12-30/ftlc-campaign/tasks/lib-037/01-header-generator/case.cpp:3:6: error: 'generator' in namespace 'std' does not name a template type`
- clang error: `/home/nick/workspace/01a2c6a1-64a8-75d2-a081-e8a6449cd367/findings/2026-12-30/ftlc-campaign/tasks/lib-037/01-header-generator/case.cpp:3:6: error: no template named 'generator' in namespace 'std'; did you mean 'iterator'?`
- **三方同输出**：false
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。

- **DIFF 产物**：`repro_min.cpp`、`dedup-search.txt`
