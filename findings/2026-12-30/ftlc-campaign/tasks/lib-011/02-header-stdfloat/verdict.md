# 02-header-stdfloat - <stdfloat> header

**判定：支持**

- **feature**：<stdfloat> header（P1467R9）
- **page**：cppreference `en/cpp/header/stdfloat.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/stdfloat.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 7ad313437b6f | `4 1.5\n` |
| clang | 1 | None | - | `` |
| ftlc | 0 | 0 | 7ad313437b6f | `4 1.5\n` |
- clang error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-011/02-header-stdfloat/case.cpp:3:18: error: no type named 'float32_t' in namespace 'std'`
- **三方同输出**：false
- **备注**：gcc==ftlc cc=0 run=0 identical (4 1.5); clang 23.1.7 cc=1 因 libstdc++16 头 <stdfloat> 依赖编译器预定义 __STDCPP_FLOAT32_T__（clang 未定义，-dM 实测），属 clang+libstdc++16 组合限制，非 ftlc 差异
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
