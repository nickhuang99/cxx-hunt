# 04-stride-view-iterator — std::ranges::stride_view<V>::iterator

**判定**：支持
**page**：`ranges/stride_view/iterator`（本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/stride_view/iterator.html`）
**paper**：P1899R3
**why**：base, ++/--, +=, +, -, cmp, [], iter_move, iter_swap 3-way identical

## 三方实测（-std=c++23 -O0；ftlc FTLC_NOCACHE=1）
| | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 663fc9c6d2fcc697cd5e27793bfb9801 |
| clang 23.1.7 | 0 | 0 | 663fc9c6d2fcc697cd5e27793bfb9801 |
| ftlc 0.5.5 | 0 | 0 | 663fc9c6d2fcc697cd5e27793bfb9801 |

same_out=true

```
[04-stride-view-iterator/case] compile: gcc=0 clang=0 ftlc=0
  gcc run_rc=0 md5=663fc9c6d2fcc697cd5e27793bfb9801 out=1 base_off=0|3 base_off=2|7 at1=9 diff=2 lt=1 ge=1 le=1 gt=1 eq=1|5 rev=5|moved=aa left=[]|swap:3,1,5|
  clang run_rc=0 md5=663fc9c6d2fcc697cd5e27793bfb9801 out=1 base_off=0|3 base_off=2|7 at1=9 diff=2 lt=1 ge=1 le=1 gt=1 eq=1|5 rev=5|moved=aa left=[]|swap:3,1,5|
  ftlc run_rc=0 md5=663fc9c6d2fcc697cd5e27793bfb9801 out=1 base_off=0|3 base_off=2|7 at1=9 diff=2 lt=1 ge=1 le=1 gt=1 eq=1|5 rev=5|moved=aa left=[]|swap:3,1,5|
```
