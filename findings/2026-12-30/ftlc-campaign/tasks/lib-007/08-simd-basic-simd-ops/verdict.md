# 08-simd-basic-simd-ops - std::simd::basic_simd (operators)

**判定：拒绝**

- **feature**：std::simd::basic_simd (operators)（P1928R15）
- **page**：cppreference `en/cpp/numeric/simd/basic_simd.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/simd/basic_simd.html`
- **标准**：-std=c++26

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 1 | None | - | `` |
- gcc error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-007/08-simd-basic-simd-ops/case.cpp:3:24: error: 'basic_simd' is not a member of 'std::simd'`
- clang error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-007/08-simd-basic-simd-ops/case.cpp:3:18: error: no member named 'simd' in namespace 'std'`
- ftlc error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-007/08-simd-basic-simd-ops/case.cpp:1:2: error: 'simd' file not found`
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
