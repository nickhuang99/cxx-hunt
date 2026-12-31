# 03-io-basic-ios-swap - std::basic_ios::swap

**判定：支持**

- **feature**：std::basic_ios::swap
- **page**：cppreference `en/cpp/io/basic ios/swap.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_ios/swap.html`
- **标准**：-std=c++11；**why**：C++11 protected swap of all state except rdbuf

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 96bb1fd94401 | `d_fail=1\n` |
| clang | 0 | 0 | 96bb1fd94401 | `d_fail=1\n` |
| ftlc | 0 | 0 | 96bb1fd94401 | `d_fail=1\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang 22.1.8（gcc16 头）/ `FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
