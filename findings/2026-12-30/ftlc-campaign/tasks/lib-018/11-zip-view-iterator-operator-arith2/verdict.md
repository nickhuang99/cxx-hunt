# 11-zip-view-iterator-operator-arith2 - zip_view::iterator::operator+ / operator-

**判定：支持**

- **feature**：zip_view::iterator::operator+ / operator-（P2321R2）
- **page**：cppreference `en/cpp/ranges/zip_view/iterator/operator_arith2.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/zip_view/iterator/operator_arith2.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 8163008c414f | `plus=3,30\nnplus=4,40\ndiff=2\nminus=2,20\nplus_assign=4,40\nminus_assign=1,10\nat=5,50\nend-begin=5\n` |
| clang | 0 | 0 | 8163008c414f | `plus=3,30\nnplus=4,40\ndiff=2\nminus=2,20\nplus_assign=4,40\nminus_assign=1,10\nat=5,50\nend-begin=5\n` |
| ftlc | 0 | 0 | 8163008c414f | `plus=3,30\nnplus=4,40\ndiff=2\nminus=2,20\nplus_assign=4,40\nminus_assign=1,10\nat=5,50\nend-begin=5\n` |
- **三方同输出**：true
- **备注**：it+n, n+it, it-n, it-it, +=/-=, it[n]; 3-way stdout identical
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
