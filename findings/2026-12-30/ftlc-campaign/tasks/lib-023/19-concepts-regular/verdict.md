# 19-concepts-regular - concepts/regular

**判定：支持**

- **feature**：concepts/regular（P0898R3）
- **page**：cppreference `en/cpp/concepts/regular.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/concepts/regular.html`
- **标准**：-std=c++20 -O0（三方一律）

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 7bb95000b921 | `regular=1 1 1\nsemi=1 1\nord=1 0\neq=1 1\nswappable=1 copyable=1\n` |
| clang | 0 | 0 | 7bb95000b921 | `regular=1 1 1\nsemi=1 1\nord=1 0\neq=1 1\nswappable=1 copyable=1\n` |
| ftlc | 0 | 0 | 7bb95000b921 | `regular=1 1 1\nsemi=1 1\nord=1 0\neq=1 1\nswappable=1 copyable=1\n` |
- **三方同输出**：true
- **备注**：regular: int and full-order R satisfy; PartialEq (== and < but no > <= >=) also regular per definition (regular = semiregular + equality_comparable); totally_ordered distinguishes the two; static_assert(regular<R>).
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
