# 12-adjacent-view-iterator-iter-swap — adjacent_view<V,N>::iterator iter_swap

**判定**：支持
**page**：`ranges/adjacent_view/iterator/iter_swap`（本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/adjacent_view/iterator/iter_swap.html`）
**paper**：P2321R2
**why**：swaps underlying elements via tuple of refs; swappable trait identical

## 三方实测（-std=c++23 -O0；ftlc FTLC_NOCACHE=1）
| | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 343107bd2672f1cad44fa25adf8c2f27 |
| clang 23.1.7 | 0 | 0 | 343107bd2672f1cad44fa25adf8c2f27 |
| ftlc 0.5.5 | 0 | 0 | 343107bd2672f1cad44fa25adf8c2f27 |

same_out=true

```
[12-adjacent-view-iterator-iter-swap/case] compile: gcc=0 clang=0 ftlc=0
  gcc run_rc=0 md5=343107bd2672f1cad44fa25adf8c2f27 out=2 3 1 4 |5 6 7 |swappable=1|
  clang run_rc=0 md5=343107bd2672f1cad44fa25adf8c2f27 out=2 3 1 4 |5 6 7 |swappable=1|
  ftlc run_rc=0 md5=343107bd2672f1cad44fa25adf8c2f27 out=2 3 1 4 |5 6 7 |swappable=1|
```
