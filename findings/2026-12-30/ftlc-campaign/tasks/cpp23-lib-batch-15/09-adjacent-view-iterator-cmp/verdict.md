# 09-adjacent-view-iterator-cmp — std::ranges::adjacent_view<V,N>::iterator comparisons

**判定**：支持
**page**：`ranges/adjacent_view/iterator/operator_cmp`（本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/adjacent_view/iterator/operator_cmp.html`）
**paper**：P2321R2
**why**：==,<,>,<=,>=,<=> on random access base identical

## 三方实测（-std=c++23 -O0；ftlc FTLC_NOCACHE=1）
| | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | f7eb768d101df04dc00f22dde6c9d087 |
| clang 23.1.7 | 0 | 0 | f7eb768d101df04dc00f22dde6c9d087 |
| ftlc 0.5.5 | 0 | 0 | f7eb768d101df04dc00f22dde6c9d087 |

same_out=true

```
[09-adjacent-view-iterator-cmp/case] compile: gcc=0 clang=0 ftlc=0
  gcc run_rc=0 md5=f7eb768d101df04dc00f22dde6c9d087 out=123 345|0111111|1 eq_end=4|d=4|
  clang run_rc=0 md5=f7eb768d101df04dc00f22dde6c9d087 out=123 345|0111111|1 eq_end=4|d=4|
  ftlc run_rc=0 md5=f7eb768d101df04dc00f22dde6c9d087 out=123 345|0111111|1 eq_end=4|d=4|
```
