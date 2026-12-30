# 18-concepts-semiregular - concepts/semiregular

**判定：支持**

- **feature**：concepts/semiregular（P0898R3）
- **page**：cppreference `en/cpp/concepts/semiregular.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/concepts/semiregular.html`
- **标准**：-std=c++20 -O0（三方一律）

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 9ef22b4d1d6a | `semireg=1 1 0 1\nsemireg_neg=0 1\nregular=1 1 0\nreg_vs_semi=1 0\n` |
| clang | 0 | 0 | 9ef22b4d1d6a | `semireg=1 1 0 1\nsemireg_neg=0 1\nregular=1 1 0\nreg_vs_semi=1 0\n` |
| ftlc | 0 | 0 | 9ef22b4d1d6a | `semireg=1 1 0 1\nsemireg_neg=0 1\nregular=1 1 0\nreg_vs_semi=1 0\n` |
- **三方同输出**：true
- **备注**：semiregular: int/SemiregOK/NoEq satisfy; MoveOnly and BadDtor (deleted dtor) rejected; semiregular does not require equality.
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
