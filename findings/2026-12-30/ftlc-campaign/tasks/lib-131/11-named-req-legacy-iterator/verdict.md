# 11-named-req-legacy-iterator - LegacyIterator named requirement

**判定：支持**

- **feature**：LegacyIterator named requirement（N4861）
- **page**：cppreference `en/cpp/named req.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/named req.html`
- **标准**：-std=c++20 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | c96ab6628081 | `it=1 traits=1 deref=1\n` |
| clang | 0 | 0 | c96ab6628081 | `it=1 traits=1 deref=1\n` |
| ftlc | 0 | 0 | c96ab6628081 | `it=1 traits=1 deref=1\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-131-o92oi9x5。
