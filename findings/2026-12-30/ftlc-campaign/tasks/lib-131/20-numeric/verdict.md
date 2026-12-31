# 20-numeric - Numeric operations (numeric library page)

**判定：支持**

- **feature**：Numeric operations (numeric library page)（N4861）
- **page**：cppreference `en/cpp/numeric.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric.html`
- **标准**：-std=c++20 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 509726aa1aeb | `sum=15 ps4=15 gcd=6 lcm=12\n` |
| clang | 0 | 0 | 509726aa1aeb | `sum=15 ps4=15 gcd=6 lcm=12\n` |
| ftlc | 0 | 0 | 509726aa1aeb | `sum=15 ps4=15 gcd=6 lcm=12\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-131-o92oi9x5。
