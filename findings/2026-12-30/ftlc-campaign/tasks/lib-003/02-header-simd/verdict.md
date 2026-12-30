# 02-header-simd - <simd> header

**判定：ftlc-unsupported**

- **feature**：<simd> header（P1928R15）
- **page**：cppreference `en/cpp/header/simd.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/simd.html`
- **标准**：-std=c++26

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | eff5bc1ef8ec | `ok\n` |
| clang | 0 | 0 | eff5bc1ef8ec | `ok\n` |
| ftlc | 1 | None | - | `` |
- ftlc error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-003/02-header-simd/case.cpp:1:2: error: 'simd' file not found`
- **三方同输出**：false
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。

- **查重**：known #937（C++26 <simd> 缺头文件，open）— 不重提
