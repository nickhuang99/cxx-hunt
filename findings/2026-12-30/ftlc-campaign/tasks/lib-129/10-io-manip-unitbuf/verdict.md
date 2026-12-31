# 10-io-manip-unitbuf - std::unitbuf / std::nounitbuf

**判定：支持**

- **feature**：std::unitbuf / std::nounitbuf（N4861）
- **page**：cppreference `en/cpp/io/manip/unitbuf.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/manip/unitbuf.html`
- **标准**：-std=c++20 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 0196c02dc48d | `s=xy\n` |
| clang | 0 | 0 | 0196c02dc48d | `s=xy\n` |
| ftlc | 0 | 0 | 0196c02dc48d | `s=xy\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-129-b93856bj。
