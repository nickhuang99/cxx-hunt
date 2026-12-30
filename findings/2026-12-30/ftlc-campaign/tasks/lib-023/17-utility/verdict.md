# 17-utility - utility

**判定：支持**

- **feature**：utility（N4861）
- **page**：cppreference `en/cpp/utility.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility.html`
- **标准**：-std=c++20 -O0（三方一律）

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | d46f9134229a | `pair=1 s tuple=1 2.5 c\nsbd=3 4 1 c\nexch=1 now=10\nas_const=1\ninplace=0\ntuple_cat=1 2\nsc=3\nelem=1\npair_eq=1\npswap=3 2\nrel=1\nunreach=1\nignore=1\n` |
| clang | 0 | 0 | d46f9134229a | `pair=1 s tuple=1 2.5 c\nsbd=3 4 1 c\nexch=1 now=10\nas_const=1\ninplace=0\ntuple_cat=1 2\nsc=3\nelem=1\npair_eq=1\npswap=3 2\nrel=1\nunreach=1\nignore=1\n` |
| ftlc | 0 | 0 | d46f9134229a | `pair=1 s tuple=1 2.5 c\nsbd=3 4 1 c\nexch=1 now=10\nas_const=1\ninplace=0\ntuple_cat=1 2\nsc=3\nelem=1\npair_eq=1\npswap=3 2\nrel=1\nunreach=1\nignore=1\n` |
- **三方同输出**：true
- **备注**：<utility>: make_pair/make_tuple/tuple_cat/tuple_size/tuple_element, structured bindings, exchange, as_const, in_place_index_t, pair swap/==, tuple relational, ignore.
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
