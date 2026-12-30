# 09-header-ranges - header/ranges

**判定：支持**

- **feature**：header/ranges（P0896R4）
- **page**：cppreference `en/cpp/header/ranges.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/ranges.html`
- **标准**：-std=c++20 -O0（三方一律）

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 8b5511f6d20c | `filter=12\ntake=1 4 9 \ncount=1\nsort=654321\nlb=2\ndollar=6\nsized=1 empty=0\niota=10\nbegin=6 last=1 enddist=6\nsplit=1\ndangling=1\nborrowed=1\nrev=1\nsubrange=2\nall=6\nra` |
| clang | 0 | 0 | 8b5511f6d20c | `filter=12\ntake=1 4 9 \ncount=1\nsort=654321\nlb=2\ndollar=6\nsized=1 empty=0\niota=10\nbegin=6 last=1 enddist=6\nsplit=1\ndangling=1\nborrowed=1\nrev=1\nsubrange=2\nall=6\nra` |
| ftlc | 0 | 0 | 8b5511f6d20c | `filter=12\ntake=1 4 9 \ncount=1\nsort=654321\nlb=2\ndollar=6\nsized=1 empty=0\niota=10\nbegin=6 last=1 enddist=6\nsplit=1\ndangling=1\nborrowed=1\nrev=1\nsubrange=2\nall=6\nra` |
- **三方同输出**：true
- **备注**：<ranges>: views::filter/transform/take/iota/reverse/split/all, ranges::count/sort/lower_bound/distance/empty/begin/end, subrange, dangling, borrowed_iterator_t, sized_range/range/view concepts.
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
