# 12-io-basic-istringstream-operator - std::basic_istringstream::operator=

**判定：支持**

- **feature**：std::basic_istringstream::operator=
- **page**：cppreference `en/cpp/io/basic istringstream/operator=.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_istringstream/operator=.html`
- **标准**：-std=c++11；**why**：C++11 move assignment of istringstream carries the read position

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | c395fddcc392 | `x=10 y=20\n` |
| clang | 0 | 0 | c395fddcc392 | `x=10 y=20\n` |
| ftlc | 0 | 0 | c395fddcc392 | `x=10 y=20\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang 22.1.8（gcc16 头）/ `FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
