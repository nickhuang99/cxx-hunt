# 05-ostream-operator-ltlt2 - operator<<(std::basic_ostream) rvalue overload

**判定：支持**

- **feature**：operator<<(std::basic_ostream) rvalue overload（P0408R7 (C++20)）
- **page**：cppreference `en/cpp/io/basic ostream/operator ltlt2.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic ostream/operator ltlt2.html`
- **标准**：-std=c++23 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | f60558cd9a60 | `a1|x\n` |
| clang | 0 | 0 | f60558cd9a60 | `a1|x\n` |
| ftlc | 0 | 0 | f60558cd9a60 | `a1|x\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-114-bc3o4at3。
