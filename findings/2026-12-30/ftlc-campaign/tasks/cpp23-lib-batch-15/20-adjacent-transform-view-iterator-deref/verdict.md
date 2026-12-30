# 20-adjacent-transform-view-iterator-deref — adjacent_transform_view<V,F,N>::iterator operator*

**判定**：支持
**page**：`ranges/adjacent_transform_view/iterator/operator_star_`（本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/adjacent_transform_view/iterator/operator_star_.html`）
**paper**：P2321R2
**why**：N=2/N=3 projections, operator[], prvalue result, const-ref projection identical

## 三方实测（-std=c++23 -O0；ftlc FTLC_NOCACHE=1）
| | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 95904b10f640361cb752e9181452f26f |
| clang 23.1.7 | 0 | 0 | 95904b10f640361cb752e9181452f26f |
| ftlc 0.5.5 | 0 | 0 | 95904b10f640361cb752e9181452f26f |

same_out=true

```
[20-adjacent-transform-view-iterator-deref/case] compile: gcc=0 clang=0 ftlc=0
  gcc run_rc=0 md5=95904b10f640361cb752e9181452f26f out=102 203 304|321 543|b99|24|
  clang run_rc=0 md5=95904b10f640361cb752e9181452f26f out=102 203 304|321 543|b99|24|
  ftlc run_rc=0 md5=95904b10f640361cb752e9181452f26f out=102 203 304|321 543|b99|24|
```
