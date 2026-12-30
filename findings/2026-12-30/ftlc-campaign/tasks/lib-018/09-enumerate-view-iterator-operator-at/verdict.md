# 09-enumerate-view-iterator-operator-at - enumerate_view::iterator::operator[]

**判定：支持**

- **feature**：enumerate_view::iterator::operator[]（P2164R9）
- **page**：cppreference `en/cpp/ranges/enumerate_view/iterator/operator_at.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/enumerate_view/iterator/operator_at.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 88040d05e8b6 | `at2=2/30 neg=1/20 at4=4/50\nwrite=99\n` |
| clang | 0 | 0 | 88040d05e8b6 | `at2=2/30 neg=1/20 at4=4/50\nwrite=99\n` |
| ftlc | 0 | 0 | 88040d05e8b6 | `at2=2/30 neg=1/20 at4=4/50\nwrite=99\n` |
- **三方同输出**：true
- **备注**：it[n] == *(it+n) for a random access base, incl. negative displacement from a later iterator; 3-way stdout identical
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
