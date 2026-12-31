# 05-io-basic-iostream-swap - std::basic_iostream::swap

**判定：支持**

- **feature**：std::basic_iostream::swap
- **page**：cppreference `en/cpp/io/basic iostream/swap.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_iostream/swap.html`
- **标准**：-std=c++11；**why**：C++11 protected swap of basic_iostream state via stringstream

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 7139ae34001f | `ok=1\n` |
| clang | 0 | 0 | 7139ae34001f | `ok=1\n` |
| ftlc | 0 | 0 | 7139ae34001f | `ok=1\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang 22.1.8（gcc16 头）/ `FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
