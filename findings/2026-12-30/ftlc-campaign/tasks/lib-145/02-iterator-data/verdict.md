# 02-iterator-data - std::data (C++17 in C++14 mode probe)

**判定：DIFF**

- **feature**：std::data (C++17 in C++14 mode probe)（N4280）
- **page**：cppreference `en/cpp/iterator/data.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/data.html`
- **标准**：-std=c++14

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 0 | 0 | 98d68ecae6d2 | `d=1\n` |
- gcc error: `/home/nick/workspace/01a2cb71-928a-7a3c-87a6-02480b834b9e/findings/2026-12-30/ftlc-campaign/tasks/lib-145/02-iterator-data/case.cpp:6:33: error: 'data' is not a member of 'std'`
- clang error: `/home/nick/workspace/01a2cb71-928a-7a3c-87a6-02480b834b9e/findings/2026-12-30/ftlc-campaign/tasks/lib-145/02-iterator-data/case.cpp:6:33: error: no member named 'data' in namespace 'std'`
- **三方同输出**：false
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang (brief: 23.1.8; binary reports 22.1.8) / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
