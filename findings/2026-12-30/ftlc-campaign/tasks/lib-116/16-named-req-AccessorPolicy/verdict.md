# 16-named-req-AccessorPolicy - C++ named requirements: AccessorPolicy

**判定：拒绝**

- **feature**：C++ named requirements: AccessorPolicy（P0009R18 (C++23)）
- **page**：cppreference `en/cpp/named req/AccessorPolicy.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/named req/AccessorPolicy.html`
- **标准**：-std=c++23 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 1 | None | - | `` |
- gcc error: `/home/nick/workspace/01a2cbce-af76-7301-80f7-88d4a6099b27/findings/2026-12-30/ftlc-campaign/tasks/lib-116/16-named-req-AccessorPolicy/case.cpp:7:60: error: 'const std::mdspan<int, std::extents<int, 18446744073709551615>, std::layout_right, `
- clang error: `/home/nick/workspace/01a2cbce-af76-7301-80f7-88d4a6099b27/findings/2026-12-30/ftlc-campaign/tasks/lib-116/16-named-req-AccessorPolicy/case.cpp:7:60: error: no member named 'ptr' in 'std::default_accessor<int>'`
- ftlc error: `/home/nick/workspace/01a2cbce-af76-7301-80f7-88d4a6099b27/findings/2026-12-30/ftlc-campaign/tasks/lib-116/16-named-req-AccessorPolicy/case.cpp:7:60: error: no member named 'ptr' in 'std::default_accessor<int>'`
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-116-nthxw2qd。
