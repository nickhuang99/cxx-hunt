# 01-io-basic-ios-set-rdbuf - std::basic_ios::set_rdbuf

**判定：支持**

- **feature**：std::basic_ios::set_rdbuf
- **page**：cppreference `en/cpp/io/basic ios/set rdbuf.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_ios/set_rdbuf.html`
- **标准**：-std=c++11；**why**：C++11 protected set_rdbuf: attaches a buffer without clearing state

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 03b53a8d5803 | `state=1\n` |
| clang | 0 | 0 | 03b53a8d5803 | `state=1\n` |
| ftlc | 0 | 0 | 03b53a8d5803 | `state=1\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang 22.1.8（gcc16 头）/ `FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
