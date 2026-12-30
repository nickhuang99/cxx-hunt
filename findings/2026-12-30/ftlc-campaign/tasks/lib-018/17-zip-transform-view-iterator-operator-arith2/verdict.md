# 17-zip-transform-view-iterator-operator-arith2 - zip_transform_view::iterator::operator+ / operator-

**判定：支持**

- **feature**：zip_transform_view::iterator::operator+ / operator-（P2321R2）
- **page**：cppreference `en/cpp/ranges/zip_transform_view/iterator/operator_arith2.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/zip_transform_view/iterator/operator_arith2.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | cdc5694cc87a | `plus=90 nplus=90\ndiff=2\nminus=40\nplus_assign=250\nminus_assign=10\nat=160\nend-begin=5\n` |
| clang | 0 | 0 | cdc5694cc87a | `plus=90 nplus=90\ndiff=2\nminus=40\nplus_assign=250\nminus_assign=10\nat=160\nend-begin=5\n` |
| ftlc | 0 | 0 | cdc5694cc87a | `plus=90 nplus=90\ndiff=2\nminus=40\nplus_assign=250\nminus_assign=10\nat=160\nend-begin=5\n` |
- **三方同输出**：true
- **备注**：it+n, n+it, it-n, it-it, it[n], +=/-=; 3-way stdout identical
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
