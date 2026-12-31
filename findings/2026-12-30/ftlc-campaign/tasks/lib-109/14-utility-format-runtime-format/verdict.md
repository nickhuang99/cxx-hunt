# lib-109/14-utility-format-runtime-format — std::runtime_format

**判定：拒绝**

- **feature**：std::runtime_format（P2918R2 (C++26)）
- **page**：cppreference `en/cpp/utility/format/runtime format.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/runtime format.html`
- **标准**：-std=c++26 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | - | - | `` |
| clang | 1 | - | - | `` |
| ftlc | 1 | - | - | `` |
- gcc error: `/home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-109/14-utility-format-runtime-format/case.cpp:4:46: error: 'runtime_format' is not a member of 'std'`
- clang error: `/home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-109/14-utility-format-runtime-format/case.cpp:4:46: error: no member named 'runtime_format' in namespace 'std'; did you mean 'range_format`
- ftlc error: `/home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-109/14-utility-format-runtime-format/case.cpp:4:41: error: use of undeclared identifier 'runtime_format'`
- **三方同输出**：false
- **备注**：三方均拒 gcc=1 clang=1 ftlc=1 ; gcc: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-109/14-utility-format-runtime-format/case.cpp:4:46: error: 'runtime_format' is not a member of 'std' | ftlc: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-109/14-utility-format-runtime-format/case.cpp:4:41: error: use of undeclared identifier 'runtime_format'
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp（mktemp）；clang 列 = clang 23.1.7（brief 所写路径 22.1.8 在 -std=c++26 下 assert 崩溃）
