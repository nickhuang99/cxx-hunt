# 19-io-basic-ofstream-basic-ofstream - std::basic_ofstream::basic_ofstream

**判定：支持**

- **feature**：std::basic_ofstream::basic_ofstream
- **page**：cppreference `en/cpp/io/basic ofstream/basic ofstream.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_ofstream/basic_ofstream.html`
- **标准**：-std=c++11；**why**：C++11 constructors: default, filename+openmode, move constructor

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 9d7c476f3bb2 | `open=0 moved=0\n` |
| clang | 0 | 0 | 9d7c476f3bb2 | `open=0 moved=0\n` |
| ftlc | 0 | 0 | 9d7c476f3bb2 | `open=0 moved=0\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang 22.1.8（gcc16 头）/ `FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
