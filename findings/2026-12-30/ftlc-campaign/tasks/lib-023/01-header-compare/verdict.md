# 01-header-compare - header/compare

**判定：支持**

- **feature**：header/compare（P0515R3）
- **page**：cppreference `en/cpp/header/compare.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/compare.html`
- **标准**：-std=c++20 -O0（三方一律）

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 8747fe524884 | `ord=1,1,0,0\nnamed=011010\ncat=1 1 1\nrtt=1\nctw=1 1 1\nso=1 wo=1 po=1\nfb=1 1 1\npt=1 1 1\neq=1 0\nsz=1\n` |
| clang | 0 | 0 | 8747fe524884 | `ord=1,1,0,0\nnamed=011010\ncat=1 1 1\nrtt=1\nctw=1 1 1\nso=1 wo=1 po=1\nfb=1 1 1\npt=1 1 1\neq=1 0\nsz=1\n` |
| ftlc | 0 | 0 | 8747fe524884 | `ord=1,1,0,0\nnamed=011010\ncat=1 1 1\nrtt=1\nctw=1 1 1\nso=1 wo=1 po=1\nfb=1 1 1\npt=1 1 1\neq=1 0\nsz=1\n` |
- **三方同输出**：true
- **备注**：<compare>: three_way_comparable*, common_comparison_category_t, compare_three_way_result_t, compare_three_way, strong/weak/partial_order (incl. NaN unordered), compare_*_order_fallback, defaulted <=> / ==, is_eq..is_gteq.
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
