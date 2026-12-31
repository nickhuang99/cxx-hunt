# lib-158/11-header-flat-set — <flat_set>

**判定：DIFF**

- **feature**：<flat_set>（P1222R4 (C++23)）
- **page**：cppreference `en/cpp/header/flat set.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/flat_set.html`
- **标准**：-std=c++11 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | - | - | `` |
| clang | 1 | - | - | `` |
| ftlc | 0 | 0 | dde3a3e914b5 | `2 1\n` |
- gcc error: `/home/nick/workspace/01a2cbff-05a5-7de3-917a-a2ebe447bca8/findings/2026-12-30/ftlc-campaign/tasks/lib-158/11-header-flat-set/case.cpp:4:10: error: ‘flat_set’ is not a member of ‘std’`
- clang error: `/home/nick/workspace/01a2cbff-05a5-7de3-917a-a2ebe447bca8/findings/2026-12-30/ftlc-campaign/tasks/lib-158/11-header-flat-set/case.cpp:4:10: error: no member named 'flat_set' in namespace 'std'`
- **三方同输出**：false
- **备注**：gcc/clang 拒 ftlc 接受: gcc=1 clang=1 ftlc=0 ; gcc=0 clang=0? no ; gcc: /home/nick/workspace/01a2cbff-05a5-7de3-917a-a2ebe447bca8/findings/2026-12-30/ftlc-campaign/tasks/lib-158/11-header-flat-set/case.cpp:4:10: error: ‘flat_set’ is not a member of ‘std’ | clang: /home/nick/workspace/01a2cbff-05a5-7de3-917a-a2ebe447bca8/findings/2026-12-30/ftlc-campaign/tasks/lib-158/11-header-flat-set/case.cpp:4:10: error: no member named 'flat_set' in namespace 'std'
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /home/nick/.gopi/sessions/01a2cbff-05a5-7de3-917a-a2ebe447bca8/sandbox
