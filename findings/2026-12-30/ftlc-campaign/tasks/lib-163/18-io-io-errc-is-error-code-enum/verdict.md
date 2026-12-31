# 18-io-io-errc-is-error-code-enum - std::is_error_code_enum<std::io_errc>

**判定：DIFF**

- **feature**：std::is_error_code_enum<std::io_errc>
- **page**：cppreference `en/cpp/io/io errc/is error code enum.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/io_errc/is_error_code_enum.html`
- **标准**：-std=c++11；**why**：C++11 trait specialization true for io_errc

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 99 | None | - | `` |
| clang | 99 | None | - | `` |
| ftlc | 0 | 0 | de46d677f295 | `t=1 ec=1\n` |
- gcc error: `SPAWN-ERROR: Command '['/mnt/sda1/gccdev/install/bin/g++', '-std=c++11', '-O0', '/home/nick/workspace/01a2cb71-96b7-7a6f-861c-1a3fd23f58d1/findings/2026-12-30/ftlc-campaign/tasks/lib-163/18-io-io-errc-is-error-code-enum/case.cpp', '-o', '/t`
- clang error: `SPAWN-ERROR: Command '['/mnt/sda2/clangdev/install/clang-22.1.8/bin/clang++', '-std=c++11', '-O0', '-isystem', '/mnt/sda1/gccdev/install/include/c++/16.2.0', '-isystem', '/mnt/sda1/gccdev/install/include/c++/16.2.0/x86_64-pc-linux-gnu', '-i`
- **三方同输出**：false
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang 22.1.8（gcc16 头）/ `FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
