# 19-named-req-range-adaptor-object - RangeAdaptorObject named requirement

**判定：支持**

- **feature**：RangeAdaptorObject named requirement（P0896R4 (C++20)）
- **page**：cppreference `en/cpp/named req/RangeAdaptorObject.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/named req/RangeAdaptorObject.html`
- **标准**：-std=c++20 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | d56b2a51a2c2 | `rev=2 t0=6\n` |
| clang | 0 | 0 | d56b2a51a2c2 | `rev=2 t0=6\n` |
| ftlc | 0 | 0 | d56b2a51a2c2 | `rev=2 t0=6\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-131-o92oi9x5。
