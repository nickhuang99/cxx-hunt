# 11-types-floating-point - std::floating-point types (std::float32_t etc.)

**判定：支持**

- **feature**：std::floating-point types (std::float32_t etc.)（P1467R9）
- **page**：cppreference `en/cpp/types/floating-point.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/floating-point.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | f42ca986bf8c | `2.5\n` |
| clang | 1 | None | - | `` |
| ftlc | 0 | 0 | f42ca986bf8c | `2.5\n` |
- clang error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-011/11-types-floating-point/case.cpp:3:13: error: no type named 'float64_t' in namespace 'std'; did you mean 'fpos64_t'?`
- **三方同输出**：false
- **备注**：gcc==ftlc identical (2.5); clang 23.1.7 cc=1 因 <stdfloat> 依赖 __STDCPP_FLOAT64_T__（clang 未定义）
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
