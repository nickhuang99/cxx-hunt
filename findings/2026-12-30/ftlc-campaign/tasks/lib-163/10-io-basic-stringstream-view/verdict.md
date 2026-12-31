# 10-io-basic-stringstream-view - std::basic_stringstream::view

**判定：DIFF**

- **feature**：std::basic_stringstream::view
- **page**：cppreference `en/cpp/io/basic stringstream/view.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_stringstream/view.html`
- **标准**：-std=c++11；**why**：C++20 view() accessor; under -std=c++11 must not exist

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 0 | 0 | 544b33b50237 | `v=xy\n` |
- gcc error: `/home/nick/workspace/01a2cb71-96b7-7a6f-861c-1a3fd23f58d1/findings/2026-12-30/ftlc-campaign/tasks/lib-163/10-io-basic-stringstream-view/case.cpp:7:10: error: 'string_view' is not a member of 'std'`
- clang error: `/home/nick/workspace/01a2cb71-96b7-7a6f-861c-1a3fd23f58d1/findings/2026-12-30/ftlc-campaign/tasks/lib-163/10-io-basic-stringstream-view/case.cpp:7:10: error: no type named 'string_view' in namespace 'std'`
- **三方同输出**：false
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang 22.1.8（gcc16 头）/ `FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
