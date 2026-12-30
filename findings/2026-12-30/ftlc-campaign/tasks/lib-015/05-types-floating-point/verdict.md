# 05-types-floating-point - std::floating-point types (std::float32_t / std::float64_t)

**判定：支持**

- **feature**：std::floating-point types (std::float32_t / std::float64_t)（P1467R9）
- **page**：cppreference `en/cpp/types/floating-point.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/floating-point.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 6840a074452e | `1.5 2.5 4\n` |
| clang | 1 | None | - | `` |
| ftlc | 0 | 0 | 6840a074452e | `1.5 2.5 4\n` |
- clang error: `/home/nick/workspace/01a2c6a1-68f2-791d-a3f0-44de312ff570/findings/2026-12-30/ftlc-campaign/tasks/lib-015/05-types-floating-point/case.cpp:4:8: error: no type named 'float32_t' in namespace 'std'`
- **三方同输出**：false
- **备注**：gcc==ftlc identical (1.5 2.5 4); clang 23.1.7 cc=1 是工具链口径所致（-dM 测得 clang 不定义 __STDCPP_FLOAT32_T__/__STDCPP_FLOAT64_T__，libstdc++ 16 <stdfloat> 按宏门空开），非 ftlc 差异；同 lib-011/11
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
