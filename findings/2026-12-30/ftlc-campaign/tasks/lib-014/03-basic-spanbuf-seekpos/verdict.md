# 03-basic-spanbuf-seekpos - std::basic_spanbuf::seekpos

**判定：DIFF**

- **feature**：std::basic_spanbuf::seekpos（P0448R4）
- **page**：cppreference `en/cpp/io/basic_spanbuf/seekpos.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_spanbuf/seekpos.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | fbe237f21297 | `0 0 0\n` |
| clang | 0 | 0 | fbe237f21297 | `0 0 0\n` |
| ftlc | 0 | 0 | 01667a6e010d | `-1 -1 3\n` |
- **三方同输出**：false
- **备注**：known #826 (no new issue)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
