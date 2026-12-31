# 20-io-basic-ofstream-close - std::basic_ofstream::close

**判定：支持**

- **feature**：std::basic_ofstream::close
- **page**：cppreference `en/cpp/io/basic ofstream/close.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_ofstream/close.html`
- **标准**：-std=c++11；**why**：closes the file; failbit set on failure

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 6373059e5def | `open=0 fail=0\n` |
| clang | 0 | 0 | 6373059e5def | `open=0 fail=0\n` |
| ftlc | 0 | 0 | 6373059e5def | `open=0 fail=0\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang 22.1.8（gcc16 头）/ `FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
