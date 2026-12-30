# 02-mbrtoc8 - std::mbrtoc8

**判定：支持**

- **feature**：std::mbrtoc8（P0482R6）
- **page**：cppreference `en/cpp/string/multibyte/mbrtoc8.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/multibyte/mbrtoc8.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 0 | 0 | 0a028597d975 | `1 65\n` |
- gcc error: `/home/nick/workspace/01a2c6a1-64a8-75d2-a081-e8a6449cd367/findings/2026-12-30/ftlc-campaign/tasks/lib-035/02-mbrtoc8/case.cpp:8:19: error: 'mbrtoc8' is not a member of 'std'; did you mean 'mbrtowc'?`
- clang error: `/home/nick/workspace/01a2c6a1-64a8-75d2-a081-e8a6449cd367/findings/2026-12-30/ftlc-campaign/tasks/lib-035/02-mbrtoc8/case.cpp:8:19: error: no member named 'mbrtoc8' in namespace 'std'`
- **三方同输出**：false
- **备注**：ftlc conforms to C++20 P0482R6; gcc16/clang23 reject because libstdc++ 16 gates std::mbrtoc8/std::c8rtomb on glibc (_GLIBCXX_USE_UCHAR_C8RTOMB_MBRTOC8_CXX20 undefined; glibc 2.35) - env limit, not an ftlc defect
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
