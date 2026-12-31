# 11-iterator-back-inserter - std::back_inserter

**判定：支持**

- **feature**：std::back_inserter（N4861）
- **page**：cppreference `en/cpp/iterator/back inserter.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/back inserter.html`
- **标准**：-std=c++20 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | b6042070e47f | `v=4 last=4 l=1\n` |
| clang | 0 | 0 | b6042070e47f | `v=4 last=4 l=1\n` |
| ftlc | 0 | 0 | b6042070e47f | `v=4 last=4 l=1\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-129-b93856bj。
