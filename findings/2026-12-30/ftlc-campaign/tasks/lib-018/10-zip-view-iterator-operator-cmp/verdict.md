# 10-zip-view-iterator-operator-cmp - zip_view::iterator::operator== / operator< / <=>

**判定：支持**

- **feature**：zip_view::iterator::operator== / operator< / <=>（P2321R2）
- **page**：cppreference `en/cpp/ranges/zip_view/iterator/operator_cmp.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/zip_view/iterator/operator_cmp.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | eaefbd1644b0 | `eq=0 ne=1 lt=1 le=1 gt=0 ge=0 cmp=1\nself=1 strong=1\nlist ez=0 lj=1\nlist_end=0 0\n` |
| clang | 0 | 0 | eaefbd1644b0 | `eq=0 ne=1 lt=1 le=1 gt=0 ge=0 cmp=1\nself=1 strong=1\nlist ez=0 lj=1\nlist_end=0 0\n` |
| ftlc | 0 | 0 | eaefbd1644b0 | `eq=0 ne=1 lt=1 le=1 gt=0 ge=0 cmp=1\nself=1 strong=1\nlist ez=0 lj=1\nlist_end=0 0\n` |
- **三方同输出**：true
- **备注**：zip(vec,vec) and zip(vec,list): ==/!=/</<=/>/>=/<=>, strong_ordering; 3-way stdout identical
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
