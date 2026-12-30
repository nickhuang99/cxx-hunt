# 13-zip-view-iterator-iter-swap - zip_view::iterator::iter_swap

**判定：支持**

- **feature**：zip_view::iterator::iter_swap（P2321R2）
- **page**：cppreference `en/cpp/ranges/zip_view/iterator/iter_swap.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/zip_view/iterator/iter_swap.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 7184ba1321d6 | `a=2,1,3 b=20,10,30\na2=3,1,2 b2=30,10,20\n` |
| clang | 0 | 0 | 7184ba1321d6 | `a=2,1,3 b=20,10,30\na2=3,1,2 b2=30,10,20\n` |
| ftlc | 0 | 0 | 7184ba1321d6 | `a=2,1,3 b=20,10,30\na2=3,1,2 b2=30,10,20\n` |
- **三方同输出**：true
- **备注**：ranges::iter_swap swaps every component of the tuple; 3-way stdout identical
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
