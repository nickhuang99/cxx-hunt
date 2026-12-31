# lib-103/20-container-mdspan-layout-right-padded — std::layout_right_padded

**判定：DIFF**

- **feature**：std::layout_right_padded（P2642R6）
- **page**：cppreference `en/cpp/container/mdspan/layout right padded.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/mdspan/layout right padded.html`
- **标准**：-std=c++26 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | -6 | d41d8cd98f00 | `` |
| clang | 0 | -6 | d41d8cd98f00 | `` |
| ftlc | 1 | - | - | `` |
- ftlc error: `/home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-103/20-container-mdspan-layout-right-padded/case.cpp:3:28: error: 'std::layout_right_padded' does not name a type`
- **三方同输出**：false
- **备注**：known family candidate: #1350 ; gcc/clang 接受 ftlc 拒: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-103/20-container-mdspan-layout-right-padded/case.cpp:3:28: error: 'std::layout_right_padded' does not name a type
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp（mktemp）；clang 列 = clang 23.1.7（brief 所写路径 22.1.8 在 -std=c++26 下 assert 崩溃）
