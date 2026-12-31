# 07-io-basic-syncbuf-swap2-dup - std::swap(std::basic_syncbuf) (member swap / emit flag)

**判定：支持**

- **feature**：std::swap(std::basic_syncbuf) (member swap / emit flag)（P0053R7 (C++20)）
- **page**：cppreference `en/cpp/io/basic syncbuf/swap2.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic syncbuf/swap2.html`
- **标准**：-std=c++20 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | a21e849d9354 | `a=0\ndone\n` |
| clang | 0 | 0 | a21e849d9354 | `a=0\ndone\n` |
| ftlc | 0 | 0 | a21e849d9354 | `a=0\ndone\n` |
- **三方同输出**：true
- **备注**：duplicate page within batch (same as 06) — aspect: ADL swap + emit flag state
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-129-b93856bj。
