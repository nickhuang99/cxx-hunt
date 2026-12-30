# 16-adjacent-transform-view-iterator-cmp — adjacent_transform_view<V,F,N>::iterator comparisons

**判定**：支持
**page**：`ranges/adjacent_transform_view/iterator/operator_cmp`（本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/adjacent_transform_view/iterator/operator_cmp.html`）
**paper**：P2321R2
**why**：==,<,>,<=,>=,<=> on random access base identical

## 三方实测（-std=c++23 -O0；ftlc FTLC_NOCACHE=1）
| | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 43ff4272be997bf94f646e2c405e35bc |
| clang 23.1.7 | 0 | 0 | 43ff4272be997bf94f646e2c405e35bc |
| ftlc 0.5.5 | 0 | 0 | 43ff4272be997bf94f646e2c405e35bc |

same_out=true

```
[16-adjacent-transform-view-iterator-cmp/case] compile: gcc=0 clang=0 ftlc=0
  gcc run_rc=0 md5=43ff4272be997bf94f646e2c405e35bc out=12 34|0111111|1 5|
  clang run_rc=0 md5=43ff4272be997bf94f646e2c405e35bc out=12 34|0111111|1 5|
  ftlc run_rc=0 md5=43ff4272be997bf94f646e2c405e35bc out=12 34|0111111|1 5|
```
