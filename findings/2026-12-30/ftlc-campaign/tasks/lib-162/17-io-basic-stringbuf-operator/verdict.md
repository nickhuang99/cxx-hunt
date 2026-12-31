# 17-io-basic-stringbuf-operator - std::basic_stringbuf::operator=

**判定：DIFF**

- **feature**：std::basic_stringbuf::operator=
- **page**：cppreference `en/cpp/io/basic stringbuf/operator=.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_stringbuf/operator=.html`
- **标准**：-std=c++11；**why**：C++11 move assignment of stringbuf carries the string and openmode

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | ab3e4fdef06d | `s=123\n` |
| clang | 99 | None | - | `` |
| ftlc | 0 | 0 | ab3e4fdef06d | `s=123\n` |
- clang error: `SPAWN-ERROR: Command '['/mnt/sda2/clangdev/install/clang-22.1.8/bin/clang++', '-std=c++11', '-O0', '-isystem', '/mnt/sda1/gccdev/install/include/c++/16.2.0', '-isystem', '/mnt/sda1/gccdev/install/include/c++/16.2.0/x86_64-pc-linux-gnu', '-i`
- **三方同输出**：false
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang 22.1.8（gcc16 头）/ `FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
