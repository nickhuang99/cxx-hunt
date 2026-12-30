# 12-zip-view-iterator-iter-move - zip_view::iterator::iter_move

**判定：支持**

- **feature**：zip_view::iterator::iter_move（P2321R2）
- **page**：cppreference `en/cpp/ranges/zip_view/iterator/iter_move.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/zip_view/iterator/iter_move.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 8a157e45ec87 | `m=aa,1 left=[aa]\nm1=bb,2 left1=[bb]\n` |
| clang | 0 | 0 | 8a157e45ec87 | `m=aa,1 left=[aa]\nm1=bb,2 left1=[bb]\n` |
| ftlc | 0 | 0 | 8a157e45ec87 | `m=aa,1 left=[aa]\nm1=bb,2 left1=[bb]\n` |
- **三方同输出**：true
- **备注**：ranges::iter_move -> tuple<iter_rvalue_reference_t<...>> and moves the payload; 3-way stdout identical
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
