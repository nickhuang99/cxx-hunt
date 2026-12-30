# 05-header-concepts - header/concepts

**判定：支持**

- **feature**：header/concepts（P0898R3）
- **page**：cppreference `en/cpp/header/concepts.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/concepts.html`
- **标准**：-std=c++20 -O0（三方一律）

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | e9b760c14bd2 | `same=1 0 1\nderived=1 0\nconv=1 1\ncommon=1\ninteg=1 1 0\nsigned=1 0\nunsign=1 0\nfp=1 1\nassign=1 0\nswappable=1\ndestruct=1\ncf=1 0\ndefinit=1 0\nmov=1 1\ncopy=1 0\neqcomp=1` |
| clang | 0 | 0 | e9b760c14bd2 | `same=1 0 1\nderived=1 0\nconv=1 1\ncommon=1\ninteg=1 1 0\nsigned=1 0\nunsign=1 0\nfp=1 1\nassign=1 0\nswappable=1\ndestruct=1\ncf=1 0\ndefinit=1 0\nmov=1 1\ncopy=1 0\neqcomp=1` |
| ftlc | 0 | 0 | e9b760c14bd2 | `same=1 0 1\nderived=1 0\nconv=1 1\ncommon=1\ninteg=1 1 0\nsigned=1 0\nunsign=1 0\nfp=1 1\nassign=1 0\nswappable=1\ndestruct=1\ncf=1 0\ndefinit=1 0\nmov=1 1\ncopy=1 0\neqcomp=1` |
- **三方同输出**：true
- **备注**：<concepts>: same_as, derived_from, convertible_to, common_reference_with, integral/signed_integral/unsigned_integral/floating_point, assignable_from, swappable, destructible, constructible_from, default_initializable, move_constructible, copy_constructible, equality_comparable, totally_ordered, movable, copyable, semiregular, regular, invocable, predicate, relation, user concept Add.
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
