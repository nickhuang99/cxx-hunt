# 02-reverse-view-views-reverse — std::ranges::reverse_view, std::views::reverse

**判定**：支持
**page**：`ranges/reverse_view`（本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/reverse_view.html`）
**paper**：P0896R4
**why**：CTAD, size, operator[], borrowed_range, double reverse all 3-way identical

## 三方实测（-std=c++23 -O0；ftlc FTLC_NOCACHE=1）
| | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | a4fd612cc5ebc238538ede026b1e4ee9 |
| clang 23.1.7 | 0 | 0 | a4fd612cc5ebc238538ede026b1e4ee9 |
| ftlc 0.5.5 | 0 | 0 | a4fd612cc5ebc238538ede026b1e4ee9 |

same_out=true

```
[02-reverse-view-views-reverse/case] compile: gcc=0 clang=0 ftlc=0
  gcc run_rc=0 md5=a4fd612cc5ebc238538ede026b1e4ee9 out=9 5 1 4 1 3 |9 5 1 4 1 3 |9 5 1 4 1 3  size=6|20 front=9 back=3|789 eq=1|
  clang run_rc=0 md5=a4fd612cc5ebc238538ede026b1e4ee9 out=9 5 1 4 1 3 |9 5 1 4 1 3 |9 5 1 4 1 3  size=6|20 front=9 back=3|789 eq=1|
  ftlc run_rc=0 md5=a4fd612cc5ebc238538ede026b1e4ee9 out=9 5 1 4 1 3 |9 5 1 4 1 3 |9 5 1 4 1 3  size=6|20 front=9 back=3|789 eq=1|
```
