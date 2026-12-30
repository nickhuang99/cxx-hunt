# 15-basic-const-iterator-iter-move-b - std::iter_move(std::basic_const_iterator)

**判定：拒绝**

- **feature**：std::iter_move(std::basic_const_iterator)（P2278R4）
- **page**：cppreference `en/cpp/iterator/basic_const_iterator/iter_move.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/basic_const_iterator/iter_move.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 1 | None | - | `` |
- gcc error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-013/15-basic-const-iterator-iter-move-b/case.cpp:6:16: error: 'iter_move' is not a member of 'std'`
- clang error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-013/15-basic-const-iterator-iter-move-b/case.cpp:6:11: error: no member named 'iter_move' in namespace 'std'; did you mean 'std::ranges::i`
- ftlc error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-013/15-basic-const-iterator-iter-move-b/case.cpp:6:16: error: no matching function for call to 'iter_move(std::basic_const_iterator<int*>)`
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
