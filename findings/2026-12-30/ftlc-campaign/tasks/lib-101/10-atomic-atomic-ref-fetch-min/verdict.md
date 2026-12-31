# 10-atomic-atomic-ref-fetch-min - std::atomic_ref<T>::fetch_min

**判定：拒绝**

- **feature**：std::atomic_ref<T>::fetch_min（P0493R5）
- **page**：cppreference `en/cpp/atomic/atomic ref/fetch min.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/atomic/atomic ref/fetch min.html`
- **标准**：-std=c++26 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 124 | None | - | `` |
| clang | 124 | None | - | `` |
| ftlc | 1 | None | - | `` |
- gcc error: `TIMEOUT`
- clang error: `TIMEOUT`
- ftlc error: `/home/nick/workspace/01a2cb71-7dd3-72ba-82e8-7a1abd59fe3d/findings/2026-12-30/ftlc-campaign/tasks/lib-101/10-atomic-atomic-ref-fetch-min/case.cpp:5:15: error: no member function named 'fetch_min' in 'std::atomic_ref<int>'`
- clang 列说明：clang 22.1.8 在 -std=c++26 下因 libstdc++ 16.2.0 的 `_CwOperators`（constant_wrapper, deducing-this）触发断言 `isPRValue()` 崩溃（ExprClassification.cpp:72），故以 clang 23.1.7 对照列（cc=124 run=None）作为 clang 判定
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / g++ (GCC) 16.2.0 / clang 22.1.8 / clang 23.1.7 (control) / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp（mktemp）
