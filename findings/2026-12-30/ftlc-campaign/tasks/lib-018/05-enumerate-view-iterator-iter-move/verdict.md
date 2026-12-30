# 05-enumerate-view-iterator-iter-move - enumerate_view::iterator::iter_move

**判定：支持**

- **feature**：enumerate_view::iterator::iter_move（P2164R9）
- **page**：cppreference `en/cpp/ranges/enumerate_view/iterator/iter_move.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/enumerate_view/iterator/iter_move.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 47f1b297833c | `m0=0/aa left0=[aa] size0=2\nm1=1/bb left1=[bb]\ntype=tuple<diff,string&&>\n` |
| clang | 0 | 0 | 47f1b297833c | `m0=0/aa left0=[aa] size0=2\nm1=1/bb left1=[bb]\ntype=tuple<diff,string&&>\n` |
| ftlc | 0 | 0 | 47f1b297833c | `m0=0/aa left0=[aa] size0=2\nm1=1/bb left1=[bb]\ntype=tuple<diff,string&&>\n` |
- **三方同输出**：true
- **备注**：ranges::iter_move -> tuple<difference_type, range_rvalue_reference_t<Base>>, value moved out; 3-way stdout identical
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
