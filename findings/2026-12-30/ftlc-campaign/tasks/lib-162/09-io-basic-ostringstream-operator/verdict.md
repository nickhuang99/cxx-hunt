# 09-io-basic-ostringstream-operator - std::basic_ostringstream::operator=

**判定：DIFF**

- **feature**：std::basic_ostringstream::operator=
- **page**：cppreference `en/cpp/io/basic ostringstream/operator=.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_ostringstream/operator=.html`
- **标准**：-std=c++11；**why**：C++11 move assignment of ostringstream carries the string

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | bd75656b84b5 | `val=42\n` |
| clang | 99 | None | - | `` |
| ftlc | 99 | None | - | `` |
- clang error: `SPAWN-ERROR: Command '['/mnt/sda2/clangdev/install/clang-22.1.8/bin/clang++', '-std=c++11', '-O0', '-isystem', '/mnt/sda1/gccdev/install/include/c++/16.2.0', '-isystem', '/mnt/sda1/gccdev/install/include/c++/16.2.0/x86_64-pc-linux-gnu', '-i`
- ftlc error: `SPAWN-ERROR: Command '['/mnt/sda2/clangdev/ftlc-0.5.9/official/ftlc-x64-linux', '-std=c++11', '-O0', '/home/nick/workspace/01a2cb71-96b7-7a6f-861c-1a3fd23f58d1/findings/2026-12-30/ftlc-campaign/tasks/lib-162/10-io-basic-ostringstream-operat`
- **三方同输出**：false
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang 22.1.8（gcc16 头）/ `FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
