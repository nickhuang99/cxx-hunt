# 10-io-basic-istream-sync - std::basic_istream::sync

**判定：支持**

- **feature**：std::basic_istream::sync
- **page**：cppreference `en/cpp/io/basic istream/sync.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_istream/sync.html`
- **标准**：-std=c++11；**why**：sync() calls rdbuf()->pubsync(); returns 0 on success (stringbuf)

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | d54daabdb6c3 | `r=0\n` |
| clang | 0 | 0 | d54daabdb6c3 | `r=0\n` |
| ftlc | 0 | 0 | d54daabdb6c3 | `r=0\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang 22.1.8（gcc16 头）/ `FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
