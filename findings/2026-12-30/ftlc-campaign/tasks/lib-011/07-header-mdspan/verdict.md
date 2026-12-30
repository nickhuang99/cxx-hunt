# 07-header-mdspan - <mdspan> header

**判定：拒绝**

- **feature**：<mdspan> header（P0009R18）
- **page**：cppreference `en/cpp/header/mdspan.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/mdspan.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 1 | None | - | `` |
- gcc error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-011/07-header-mdspan/case.cpp:4:4: error: no match for call to '(std::mdspan<int, std::extents<int, 2, 3> >) (int, int)'`
- clang error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-011/07-header-mdspan/case.cpp:4:3: error: type 'std::mdspan<int, std::extents<int, 2, 3>>' does not provide a call operator`
- ftlc error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-011/07-header-mdspan/case.cpp:4:4: error: no member function named 'operator()' in 'std::mdspan<int, std::extents<int, 2, 3>, std::layout_`
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
