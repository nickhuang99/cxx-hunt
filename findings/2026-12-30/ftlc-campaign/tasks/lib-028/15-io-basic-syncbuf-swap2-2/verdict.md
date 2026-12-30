# 15-io-basic-syncbuf-swap2-2 - std::swap(std::basic_syncbuf) (member swap / emit flag)

**判定：支持**

- **feature**：std::swap(std::basic_syncbuf) (member swap / emit flag)（P0053R7）
- **page**：cppreference `en/cpp/io/basic syncbuf/swap2.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic syncbuf/swap2.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | a21e849d9354 | `a=0\ndone\n` |
| clang | 0 | 0 | a21e849d9354 | `a=0\ndone\n` |
| ftlc | 0 | 0 | a21e849d9354 | `a=0\ndone\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
