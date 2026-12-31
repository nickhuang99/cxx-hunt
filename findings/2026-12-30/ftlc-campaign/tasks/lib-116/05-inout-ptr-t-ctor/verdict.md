# 05-inout-ptr-t-ctor - std::inout_ptr_t<Smart,Pointer,Args...>::inout_ptr_t

**判定：拒绝**

- **feature**：std::inout_ptr_t<Smart,Pointer,Args...>::inout_ptr_t（P1132R8 (C++23)）
- **page**：cppreference `en/cpp/memory/inout ptr t/inout ptr t.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/inout ptr t/inout ptr t.html`
- **标准**：-std=c++23 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 1 | None | - | `` |
- gcc error: `/home/nick/workspace/01a2cbce-af76-7301-80f7-88d4a6099b27/findings/2026-12-30/ftlc-campaign/tasks/lib-116/05-inout-ptr-t-ctor/case.cpp:4:39: error: wrong number of template arguments (1, should be at least 2)`
- clang error: `/home/nick/workspace/01a2cbce-af76-7301-80f7-88d4a6099b27/findings/2026-12-30/ftlc-campaign/tasks/lib-116/05-inout-ptr-t-ctor/case.cpp:4:26: error: too few template arguments for class template 'inout_ptr_t'`
- ftlc error: `/home/nick/workspace/01a2cbce-af76-7301-80f7-88d4a6099b27/findings/2026-12-30/ftlc-campaign/tasks/lib-116/05-inout-ptr-t-ctor/case.cpp:4:41: error: too few template arguments for 'inout_ptr_t'`
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-116-nthxw2qd。
