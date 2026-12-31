# 07-spanbuf-seekpos - std::basic_spanbuf::seekpos

**判定：拒绝**

- **feature**：std::basic_spanbuf::seekpos（P0448R4 (C++23)）
- **page**：cppreference `en/cpp/io/basic spanbuf/seekpos.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic spanbuf/seekpos.html`
- **标准**：-std=c++23 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 1 | None | - | `` |
- gcc error: `/home/nick/workspace/01a2cb71-7ebf-7b7d-bb51-cef0ff7c8d4b/findings/2026-12-30/ftlc-campaign/tasks/lib-114/07-spanbuf-seekpos/case.cpp:3:71: error: request for member 'sputn' in 'sb', which is of non-class type 'std::spanbuf(std::span<char, `
- clang error: `/home/nick/workspace/01a2cb71-7ebf-7b7d-bb51-cef0ff7c8d4b/findings/2026-12-30/ftlc-campaign/tasks/lib-114/07-spanbuf-seekpos/case.cpp:3:70: error: member reference base type 'std::spanbuf (std::span<char>)' (aka 'basic_spanbuf<char> (std::s`
- ftlc error: `/home/nick/workspace/01a2cb71-7ebf-7b7d-bb51-cef0ff7c8d4b/findings/2026-12-30/ftlc-campaign/tasks/lib-114/07-spanbuf-seekpos/case.cpp:3:70: error: member access on 'sb', which is a function`
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-114-bc3o4at3。
