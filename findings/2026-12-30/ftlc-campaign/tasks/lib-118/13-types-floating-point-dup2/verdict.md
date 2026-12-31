# 13-types-floating-point-dup2 - Fixed width floating-point types: std::float16_t

**判定：支持**

- **feature**：Fixed width floating-point types: std::float16_t（P1467R9 (C++23)）
- **page**：cppreference `en/cpp/types/floating-point.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/floating-point.html`
- **标准**：-std=c++23 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | dde3a3e914b5 | `2 1\n` |
| clang | 1 | None | - | `` |
| ftlc | 0 | 0 | dde3a3e914b5 | `2 1\n` |
- clang error: `/home/nick/workspace/01a2cbce-af76-7301-80f7-88d4a6099b27/findings/2026-12-30/ftlc-campaign/tasks/lib-118/13-types-floating-point-dup2/case.cpp:3:18: error: no type named 'float16_t' in namespace 'std'`
- **三方同输出**：false
- **备注**：duplicate page within batch — aspect: float16_t conversion; gcc==ftlc cc=0 run=0 identical; clang 22.1.8 cc=1 因 __STDCPP_FLOAT16_T__/__STDCPP_FLOAT64_T__ 未定义（libstdc++16+clang 组合限制，非 ftlc 差异）
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-118-ori8e859。
