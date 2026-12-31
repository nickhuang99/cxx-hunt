# 11-spanbuf-swap2 - std::swap(std::basic_spanbuf)

**判定：拒绝**

- **feature**：std::swap(std::basic_spanbuf)（P0448R4 (C++23)）
- **page**：cppreference `en/cpp/io/basic spanbuf/swap2.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic spanbuf/swap2.html`
- **标准**：-std=c++23 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 1 | None | - | `` |
- gcc error: `/home/nick/workspace/01a2cb71-7ebf-7b7d-bb51-cef0ff7c8d4b/findings/2026-12-30/ftlc-campaign/tasks/lib-114/11-spanbuf-swap2/case.cpp:5:7: error: no matching function for call to 'swap(std::spanbuf (&)(std::span<char, 18446744073709551615>), `
- clang error: `/home/nick/workspace/01a2cb71-7ebf-7b7d-bb51-cef0ff7c8d4b/findings/2026-12-30/ftlc-campaign/tasks/lib-114/11-spanbuf-swap2/case.cpp:5:3: error: no matching function for call to 'swap'`
- ftlc error: `/home/nick/workspace/01a2cb71-7ebf-7b7d-bb51-cef0ff7c8d4b/findings/2026-12-30/ftlc-campaign/tasks/lib-114/11-spanbuf-swap2/case.cpp:5:8: error: invalid conversion from 'std::basic_spanbuf<char> (*)(std::span<char, 18446744073709551615>)' to`
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-114-bc3o4at3。
