# lib-106/15-locale-locale-encoding-v2 — std::locale::encoding

**判定：拒绝**

- **feature**：std::locale::encoding（P1885R12 P2862R1）
- **page**：cppreference `en/cpp/locale/locale/encoding.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/locale/locale/encoding.html`
- **标准**：-std=c++26 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | - | - | `` |
| clang | 1 | - | - | `` |
| ftlc | 1 | - | - | `` |
- gcc error: `collect2: error: ld returned 1 exit status`
- clang error: `clang++: error: linker command failed with exit code 1 (use -v to see invocation)`
- ftlc error: `/home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-106/15-locale-locale-encoding-v2/case.cpp:3:39: error: no member function named 'encoding' in 'std::locale'`
- **三方同输出**：false
- **备注**：三方均拒 gcc=1 clang=1 ftlc=1 ; gcc: collect2: error: ld returned 1 exit status | ftlc: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-106/15-locale-locale-encoding-v2/case.cpp:3:39: error: no member function named 'encoding' in 'std::locale'
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp（mktemp）；clang 列 = clang 23.1.7（brief 所写路径 22.1.8 在 -std=c++26 下 assert 崩溃）
