# lib-158/10-header-exception — <exception>

**判定：DIFF**

- **feature**：<exception>（N3337 18.8）
- **page**：cppreference `en/cpp/header/exception.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/exception.html`
- **标准**：-std=c++11 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | - | - | `` |
| clang | 1 | - | - | `` |
| ftlc | 0 | 0 | 126f05feb572 | `1\n0\n` |
- gcc error: `/home/nick/workspace/01a2cbff-05a5-7de3-917a-a2ebe447bca8/findings/2026-12-30/ftlc-campaign/tasks/lib-158/10-header-exception/case.cpp:4:22: error: ‘runtime_error’ is not a member of ‘std’`
- clang error: `/home/nick/workspace/01a2cbff-05a5-7de3-917a-a2ebe447bca8/findings/2026-12-30/ftlc-campaign/tasks/lib-158/10-header-exception/case.cpp:4:22: error: no member named 'runtime_error' in namespace 'std'`
- **三方同输出**：false
- **备注**：gcc/clang 拒 ftlc 接受: gcc=1 clang=1 ftlc=0 ; gcc=0 clang=0? no ; gcc: /home/nick/workspace/01a2cbff-05a5-7de3-917a-a2ebe447bca8/findings/2026-12-30/ftlc-campaign/tasks/lib-158/10-header-exception/case.cpp:4:22: error: ‘runtime_error’ is not a member of ‘std’ | clang: /home/nick/workspace/01a2cbff-05a5-7de3-917a-a2ebe447bca8/findings/2026-12-30/ftlc-campaign/tasks/lib-158/10-header-exception/case.cpp:4:22: error: no member named 'runtime_error' in namespace 'std'
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /home/nick/.gopi/sessions/01a2cbff-05a5-7de3-917a-a2ebe447bca8/sandbox
