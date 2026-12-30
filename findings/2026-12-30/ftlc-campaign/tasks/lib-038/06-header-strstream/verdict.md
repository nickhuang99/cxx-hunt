# 06-header-strstream - <strstream> header (deprecated)

**判定：ftlc-unsupported**

- **feature**：<strstream> header (deprecated)（N/A）
- **page**：cppreference `en/cpp/header/strstream.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/strstream.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 9f1348de403d | `[42]\n` |
| clang | 0 | 0 | 9f1348de403d | `[42]\n` |
| ftlc | 1 | None | - | `` |
- ftlc error: `/home/nick/workspace/01a2c6a1-64a8-75d2-a081-e8a6449cd367/findings/2026-12-30/ftlc-campaign/tasks/lib-038/06-header-strstream/case.cpp:3:27: error: use of undeclared identifier 'ostrstream'`
- **三方同输出**：false
- **备注**：documented ftlc-unsupported (docs/differences.md: No C++98 binders or <strstream>; preprocess.cpp:2740 excludes strstream); gcc/clang cc=0 via libstdc++ backward header - same as cpp20-lib-batch-16/07-strstream - not a bug
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
