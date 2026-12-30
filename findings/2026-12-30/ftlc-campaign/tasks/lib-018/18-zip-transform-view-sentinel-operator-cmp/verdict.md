# 18-zip-transform-view-sentinel-operator-cmp - zip_transform_view::sentinel::operator==

**判定：支持**

- **feature**：zip_transform_view::sentinel::operator==（P2321R2）
- **page**：cppreference `en/cpp/ranges/zip_transform_view/sentinel/operator_cmp.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/zip_transform_view/sentinel/operator_cmp.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 7d50141bcf93 | `distinct=1\nn=3 at_end=1\nbegin_eq_end=0 ne_end=1\nfilter n=3 eq_end=0\nnc eq_end=0 ne=1\nnc n=3 eq_end=0\n` |
| clang | 0 | 0 | 7d50141bcf93 | `distinct=1\nn=3 at_end=1\nbegin_eq_end=0 ne_end=1\nfilter n=3 eq_end=0\nnc eq_end=0 ne=1\nnc n=3 eq_end=0\n` |
| ftlc | 0 | 0 | 7d50141bcf93 | `distinct=1\nn=3 at_end=1\nbegin_eq_end=0 ne_end=1\nfilter n=3 eq_end=0\nnc eq_end=0 ne=1\nnc n=3 eq_end=0\n` |
- **三方同输出**：true
- **备注**：iterator == sentinel: over (vec,list), over (filter,filter), and over a non-common sized base; 3-way stdout identical
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
