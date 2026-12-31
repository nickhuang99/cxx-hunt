# 16-header-stdfloat - Standard library header <stdfloat>

**判定：支持**

- **feature**：Standard library header <stdfloat>（P1467R9 (C++23)）
- **page**：cppreference `en/cpp/header/stdfloat.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/stdfloat.html`
- **标准**：-std=c++23 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | f55eab8f43f7 | `8 4 2\n` |
| clang | 1 | None | - | `` |
| ftlc | 0 | 0 | f55eab8f43f7 | `8 4 2\n` |
- clang error: `/home/nick/workspace/01a2cb71-7ebf-7b7d-bb51-cef0ff7c8d4b/findings/2026-12-30/ftlc-campaign/tasks/lib-113/16-header-stdfloat/case.cpp:3:13: error: no type named 'float64_t' in namespace 'std'; did you mean 'fpos64_t'?`
- **三方同输出**：false
- **备注**：gcc==ftlc cc=0 run=0 md5 identical; clang 22.1.8 cc=1 系 libstdc++16 <stdfloat> 依赖编译器预定义 __STDCPP_FLOAT32_T__（clang 未定义）— clang+libstdc++16 组合限制，非 ftlc 差异（同 lib-011/02、lib-015/05）
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-113-pz0j6poc。
