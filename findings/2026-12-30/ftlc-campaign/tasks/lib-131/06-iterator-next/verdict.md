# 06-iterator-next - std::next

**判定：支持**

- **feature**：std::next（N4861）
- **page**：cppreference `en/cpp/iterator/next.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/next.html`
- **标准**：-std=c++20 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | a0bbcc1b4ddd | `v=3 k=2\nvn=3\n` |
| clang | 0 | 0 | a0bbcc1b4ddd | `v=3 k=2\nvn=3\n` |
| ftlc | 0 | 0 | a0bbcc1b4ddd | `v=3 k=2\nvn=3\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-131-o92oi9x5。
