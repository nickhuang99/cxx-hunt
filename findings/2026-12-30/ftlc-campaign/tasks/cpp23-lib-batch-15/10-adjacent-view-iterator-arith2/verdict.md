# 10-adjacent-view-iterator-arith2 — adjacent_view<V,N>::iterator operator+/operator-

**判定**：支持
**page**：`ranges/adjacent_view/iterator/operator_arith2`（本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/adjacent_view/iterator/operator_arith2.html`）
**paper**：P2321R2
**why**：it+n, n+it, it-n, it-it, sentinel-it identical

## 三方实测（-std=c++23 -O0；ftlc FTLC_NOCACHE=1）
| | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 34f75df7f28780ea5c575b8fdda4fbb3 |
| clang 23.1.7 | 0 | 0 | 34f75df7f28780ea5c575b8fdda4fbb3 |
| ftlc 0.5.5 | 0 | 0 | 34f75df7f28780ea5c575b8fdda4fbb3 |

same_out=true

```
[10-adjacent-view-iterator-arith2/case] compile: gcc=0 clang=0 ftlc=0
  gcc run_rc=0 md5=34f75df7f28780ea5c575b8fdda4fbb3 out=10,20 30,40 20,30|2 -2 1 rem=4 -4|40 after-=1|
  clang run_rc=0 md5=34f75df7f28780ea5c575b8fdda4fbb3 out=10,20 30,40 20,30|2 -2 1 rem=4 -4|40 after-=1|
  ftlc run_rc=0 md5=34f75df7f28780ea5c575b8fdda4fbb3 out=10,20 30,40 20,30|2 -2 1 rem=4 -4|40 after-=1|
```
