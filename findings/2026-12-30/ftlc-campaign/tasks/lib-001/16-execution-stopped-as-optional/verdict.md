# 16-execution-stopped-as-optional - std::execution::stopped_as_optional

**判定：拒绝**

- **feature**：std::execution::stopped_as_optional（P2300R10）
- **page**：cppreference `en/cpp/execution/stopped_as_optional.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/execution/stopped_as_optional.html`
- **标准**：-std=c++26

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 1 | None | - | `` |
- gcc error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-001/16-execution-stopped-as-optional/case.cpp:3:38: error: 'stopped_as_optional' is not a member of 'std::execution'`
- clang error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-001/16-execution-stopped-as-optional/case.cpp:3:38: error: no member named 'stopped_as_optional' in namespace 'std::execution'`
- ftlc error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-001/16-execution-stopped-as-optional/case.cpp:3:22: error: use of undeclared identifier 'stopped_as_optional'`
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
