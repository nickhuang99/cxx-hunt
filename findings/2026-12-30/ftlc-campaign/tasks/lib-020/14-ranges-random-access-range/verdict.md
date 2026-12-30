# 14-ranges-random-access-range - std::ranges::random_access_range

**判定：支持**

- **feature**：std::ranges::random_access_range（P0896R4）
- **page**：cppreference `en/cpp/ranges/random_access_range.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/random_access_range.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 79ffe7289c5a | `third=7 diff=2 cmp=1 ra_vec=1 ra_list=0 ra_deq=1 ra_arr=1 cont_vec=1\n` |
| clang | 0 | 0 | 79ffe7289c5a | `third=7 diff=2 cmp=1 ra_vec=1 ra_list=0 ra_deq=1 ra_arr=1 cont_vec=1\n` |
| ftlc | 0 | 0 | 79ffe7289c5a | `third=7 diff=2 cmp=1 ra_vec=1 ra_list=0 ra_deq=1 ra_arr=1 cont_vec=1\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
