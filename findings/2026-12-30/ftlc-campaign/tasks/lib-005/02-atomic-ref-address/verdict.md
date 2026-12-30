# 02-atomic-ref-address - std::atomic_ref<T>::address

**判定：拒绝**

- **feature**：std::atomic_ref<T>::address（P1960R0）
- **page**：cppreference `en/cpp/atomic/atomic_ref/address.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/atomic/atomic_ref/address.html`
- **标准**：-std=c++26

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 1 | None | - | `` |
- gcc error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-005/02-atomic-ref-address/case.cpp:6:3: error: 'void*' is not a pointer-to-object type`
- clang error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-005/02-atomic-ref-address/case.cpp:6:3: error: indirection not permitted on operand of type '_Address_return_t' (aka 'void *')`
- ftlc error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-005/02-atomic-ref-address/case.cpp:5:14: error: no member function named 'address' in 'std::atomic_ref<long>'`
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
