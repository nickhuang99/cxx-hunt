# 08-operator-new - operator new / operator new[]

**判定：支持**

- **feature**：operator new / operator new[]（N3337 (C++11)）
- **page**：cppreference `en/cpp/memory/new/operator new.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/new/operator new.html`
- **标准**：-std=c++23 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 7d42a7a9898b | `5 6 1\n` |
| clang | 0 | 0 | 7d42a7a9898b | `5 6 1\n` |
| ftlc | 0 | 0 | 7d42a7a9898b | `5 6 1\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-116-nthxw2qd。
