# 11-layout-left-padded - std::layout_left_padded

**判定：DIFF**

- **feature**：std::layout_left_padded（P2642R6）
- **page**：cppreference `en/cpp/container/mdspan/layout_left_padded.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/mdspan/layout_left_padded.html`
- **标准**：-std=c++26

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | ff2839a93b3e | `4 9\n` |
| clang | 0 | 0 | ff2839a93b3e | `4 9\n` |
| ftlc | 1 | None | - | `` |
- ftlc error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-003/11-layout-left-padded/case.cpp:3:28: error: 'std::layout_left_padded' does not name a type`
- **三方同输出**：false
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。

- **查重**：known #1350（C++26: std::layout_left_padded / layout_right_padded missing from <mdspan> (P2642R6)）— 不重提，见 dedup-search.txt / issue-draft 不新建
