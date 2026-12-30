# 04-enumerate-view-iterator-operator-arith2 - enumerate_view::iterator::operator+ / operator-

**判定：支持**

- **feature**：enumerate_view::iterator::operator+ / operator-（P2164R9）
- **page**：cppreference `en/cpp/ranges/enumerate_view/iterator/operator_arith2.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/enumerate_view/iterator/operator_arith2.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 55e5029c64ea | `idx=2 val=30 idx2=2 val2=30\ndiff=2\nminus=1/20\nplus_assign=3\nminus_assign=0\nbegin_plus_end=5 end_begin=5\n` |
| clang | 0 | 0 | 55e5029c64ea | `idx=2 val=30 idx2=2 val2=30\ndiff=2\nminus=1/20\nplus_assign=3\nminus_assign=0\nbegin_plus_end=5 end_begin=5\n` |
| ftlc | 0 | 0 | 55e5029c64ea | `idx=2 val=30 idx2=2 val2=30\ndiff=2\nminus=1/20\nplus_assign=3\nminus_assign=0\nbegin_plus_end=5 end_begin=5\n` |
- **三方同输出**：true
- **备注**：it+n, n+it, it-n, it-it, +=/-= on a random access base; 3-way stdout identical
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
