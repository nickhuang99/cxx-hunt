# 03-utility-ranges-swap - std::ranges::swap (C++20 in C++14 probe)

**判定：拒绝**

- **feature**：std::ranges::swap (C++20 in C++14 probe)（P0896R4）
- **page**：cppreference `en/cpp/utility/ranges/swap.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/ranges/swap.html`
- **标准**：-std=c++14

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 1 | None | - | `` |
- gcc error: `/home/nick/workspace/01a2cb71-928a-7a3c-87a6-02480b834b9e/findings/2026-12-30/ftlc-campaign/tasks/lib-146/03-utility-ranges-swap/case.cpp:5:10: error: 'std::ranges' has not been declared`
- clang error: `/home/nick/workspace/01a2cb71-928a-7a3c-87a6-02480b834b9e/findings/2026-12-30/ftlc-campaign/tasks/lib-146/03-utility-ranges-swap/case.cpp:5:10: error: no member named 'ranges' in namespace 'std'`
- ftlc error: `/home/nick/workspace/01a2cb71-928a-7a3c-87a6-02480b834b9e/findings/2026-12-30/ftlc-campaign/tasks/lib-146/03-utility-ranges-swap/case.cpp:5:10: error: use of undeclared identifier 'ranges'`
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang (brief: 23.1.8; binary reports 22.1.8) / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
