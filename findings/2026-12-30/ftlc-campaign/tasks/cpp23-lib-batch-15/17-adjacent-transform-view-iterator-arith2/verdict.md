# 17-adjacent-transform-view-iterator-arith2 — adjacent_transform_view<V,F,N>::iterator operator+/operator-

**判定**：支持
**page**：`ranges/adjacent_transform_view/iterator/operator_arith2`（本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/adjacent_transform_view/iterator/operator_arith2.html`）
**paper**：P2321R2
**why**：it+n, n+it, it-n, it-it, sentinel-it identical

## 三方实测（-std=c++23 -O0；ftlc FTLC_NOCACHE=1）
| | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 335e71a39144e0fadfa5338a0ec102f1 |
| clang 23.1.7 | 0 | 0 | 335e71a39144e0fadfa5338a0ec102f1 |
| ftlc 0.5.5 | 0 | 0 | 335e71a39144e0fadfa5338a0ec102f1 |

same_out=true

```
[17-adjacent-transform-view-iterator-arith2/case] compile: gcc=0 clang=0 ftlc=0
  gcc run_rc=0 md5=335e71a39144e0fadfa5338a0ec102f1 out=3 7 5|2 -2 1|4 -4|9 1|
  clang run_rc=0 md5=335e71a39144e0fadfa5338a0ec102f1 out=3 7 5|2 -2 1|4 -4|9 1|
  ftlc run_rc=0 md5=335e71a39144e0fadfa5338a0ec102f1 out=3 7 5|2 -2 1|4 -4|9 1|
```
