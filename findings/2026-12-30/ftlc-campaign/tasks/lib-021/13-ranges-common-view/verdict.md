# 13-ranges-common-view - std::ranges::common_view / views::common

**判定：支持**

- **feature**：std::ranges::common_view / views::common（P0896R4）
- **page**：cppreference `en/cpp/ranges/common_view.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/common_view.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 1fd15943f3db | `0\n3 0 3\n` |
| clang | 0 | 0 | 1fd15943f3db | `0\n3 0 3\n` |
| ftlc | 0 | 0 | 1fd15943f3db | `0\n3 0 3\n` |
- **三方同输出**：true
- **备注**：take_while_view is not common_range (begin/end sentinel differ); views::common makes it common_range; iteration count and base() preserved
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
