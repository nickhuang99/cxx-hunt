# 12-io-c-fscanf - std::scanf / std::fscanf / std::sscanf

**判定：DIFF**

- **feature**：std::scanf / std::fscanf / std::sscanf
- **page**：cppreference `en/cpp/io/c/fscanf.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/c/fscanf.html`
- **标准**：-std=c++11；**why**：C++11 C-style formatted input wrappers; sscanf return value

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 99 | None | - | `` |
| clang | 99 | None | - | `` |
| ftlc | 0 | 0 | de5e79323f77 | `r=3 a=12 b=34 s=hi\n` |
- gcc error: `SPAWN-ERROR: Command '['/mnt/sda1/gccdev/install/bin/g++', '-std=c++11', '-O0', '/home/nick/workspace/01a2cb71-96b7-7a6f-861c-1a3fd23f58d1/findings/2026-12-30/ftlc-campaign/tasks/lib-163/12-io-c-fscanf/case.cpp', '-o', '/tmp/ftlc-worker-2wr`
- clang error: `SPAWN-ERROR: Command '['/mnt/sda2/clangdev/install/clang-22.1.8/bin/clang++', '-std=c++11', '-O0', '-isystem', '/mnt/sda1/gccdev/install/include/c++/16.2.0', '-isystem', '/mnt/sda1/gccdev/install/include/c++/16.2.0/x86_64-pc-linux-gnu', '-i`
- **三方同输出**：false
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang 22.1.8（gcc16 头）/ `FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
