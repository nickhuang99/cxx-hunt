# 17-ranges-generate-random - std::ranges::generate_random

**判定：拒绝**

- **feature**：std::ranges::generate_random（P1068R11）
- **page**：cppreference `en/cpp/algorithm/ranges/generate_random.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/generate_random.html`
- **标准**：-std=c++26

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 1 | None | - | `` |
- gcc error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-002/17-ranges-generate-random/case.cpp:6:16: error: 'generate_random' is not a member of 'std::ranges'; did you mean 'generate_n'?`
- clang error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-002/17-ranges-generate-random/case.cpp:6:16: error: no member named 'generate_random' in namespace 'std::ranges'; did you mean 'generate_n`
- ftlc error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-002/17-ranges-generate-random/case.cpp:6:8: error: use of undeclared identifier 'ranges'`
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
