# 20-io-basic-stringbuf-get-allocator - std::basic_stringbuf::get_allocator

**判定：支持**

- **feature**：std::basic_stringbuf::get_allocator（N4861）
- **page**：cppreference `en/cpp/io/basic stringbuf/get allocator.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic stringbuf/get allocator.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 53058f518613 | `s=abc same=1 len=3\n` |
| clang | 0 | 0 | 53058f518613 | `s=abc same=1 len=3\n` |
| ftlc | 0 | 0 | 53058f518613 | `s=abc same=1 len=3\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
