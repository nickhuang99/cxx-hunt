# 08-enumerate-view-iterator-operator-star - enumerate_view::iterator::operator*

**判定：支持**

- **feature**：enumerate_view::iterator::operator*（P2164R9）
- **page**：cppreference `en/cpp/ranges/enumerate_view/iterator/operator_star_.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/enumerate_view/iterator/operator_star_.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 9303f7d5b2af | `0:aa wrote=zz 1:bb\nconst=0:zz\n` |
| clang | 0 | 0 | 9303f7d5b2af | `0:aa wrote=zz 1:bb\nconst=0:zz\n` |
| ftlc | 0 | 0 | 9303f7d5b2af | `0:aa wrote=zz 1:bb\nconst=0:zz\n` |
- **三方同输出**：true
- **备注**：*it -> tuple<difference_type, range_reference_t<Base>> (index, element reference); 3-way stdout identical
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
