# 08-header-span - header/span

**判定：支持**

- **feature**：header/span（P0122R7）
- **page**：cppreference `en/cpp/header/span.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/span.html`
- **标准**：-std=c++20 -O0（三方一律）

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 30617c878e5b | `sp=5 3 front=1 back=5\nmod=20\nsub=2 3 4\nfl=3 2\nbytes=20 asbytes=20\nwb=255\nsum=287 n=5\nfixed=3 8 dync=1\nvec=3 30 empty=1\ne=0 first=0\nconst=9\nconv=5\nsubspan_end=0\n` |
| clang | 0 | 0 | 30617c878e5b | `sp=5 3 front=1 back=5\nmod=20\nsub=2 3 4\nfl=3 2\nbytes=20 asbytes=20\nwb=255\nsum=287 n=5\nfixed=3 8 dync=1\nvec=3 30 empty=1\ne=0 first=0\nconst=9\nconv=5\nsubspan_end=0\n` |
| ftlc | 0 | 0 | 30617c878e5b | `sp=5 3 front=1 back=5\nmod=20\nsub=2 3 4\nfl=3 2\nbytes=20 asbytes=20\nwb=255\nsum=287 n=5\nfixed=3 8 dync=1\nvec=3 30 empty=1\ne=0 first=0\nconst=9\nconv=5\nsubspan_end=0\n` |
- **三方同输出**：true
- **备注**：<span>: CTAD from array/vector, operator[]/front/back/size/size_bytes, subspan/first/last, as_bytes/as_writable_bytes, fixed-extent span<int,3>, dynamic_extent, const conversion, empty span.
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
