# 13-utility-nontype - std::nontype, std::nontype_t

**判定：拒绝**

- **feature**：std::nontype, std::nontype_t（P2781R4）
- **page**：cppreference `en/cpp/utility/nontype.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/nontype.html`
- **标准**：-std=c++26

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 1 | None | - | `` |
- gcc error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-002/13-utility-nontype/case.cpp:3:28: error: 'nontype_t' in namespace 'std' does not name a template type; did you mean 'common_type_t'?`
- clang error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-002/13-utility-nontype/case.cpp:3:28: error: no template named 'nontype_t' in namespace 'std'`
- ftlc error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-002/13-utility-nontype/case.cpp:3:28: error: 'std::nontype_t' does not name a type`
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
