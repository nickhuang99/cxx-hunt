# 15-ranges-common-range - std::ranges::common_range

**判定：支持**

- **feature**：std::ranges::common_range（P0896R4）
- **page**：cppreference `en/cpp/ranges/common_range.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/common_range.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 386dde9a6b91 | `n=2 common_vec=1 common_nc=0 common_list=1 common_sv=1 fwd_nc=1\n` |
| clang | 0 | 0 | 386dde9a6b91 | `n=2 common_vec=1 common_nc=0 common_list=1 common_sv=1 fwd_nc=1\n` |
| ftlc | 0 | 0 | 386dde9a6b91 | `n=2 common_vec=1 common_nc=0 common_list=1 common_sv=1 fwd_nc=1\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
