# 18-adjacent-transform-view-sentinel-cmp — adjacent_transform_view<V,F,N>::sentinel operator==

**判定**：DIFF
**page**：`ranges/adjacent_transform_view/sentinel/operator_cmp`（本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/adjacent_transform_view/sentinel/operator_cmp.html`）
**paper**：P2321R2
**why**：non-common base: adjacent_transform_view common_range ftlc=1 vs gcc=clang=0 (#833/#1367 family) -> draft

## 三方实测（-std=c++23 -O0；ftlc FTLC_NOCACHE=1）
| | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 4d2a556188800e37f6a569bf16307531 |
| clang 23.1.7 | 0 | 0 | 4d2a556188800e37f6a569bf16307531 |
| ftlc 0.5.5 | 0 | 0 | 11e178626c78742df3dfb8094ebc3478 |

same_out=false

```
[18-adjacent-transform-view-sentinel-cmp/case] compile: gcc=0 clang=0 ftlc=0
  gcc run_rc=0 md5=4d2a556188800e37f6a569bf16307531 out=distinct=1 common=0 001 2 6 12 20 30 end_eq=1|
  clang run_rc=0 md5=4d2a556188800e37f6a569bf16307531 out=distinct=1 common=0 001 2 6 12 20 30 end_eq=1|
  ftlc run_rc=0 md5=11e178626c78742df3dfb8094ebc3478 out=distinct=0 common=1 001 2 6 12 20 30 end_eq=1|
```

**DIFF 详情**：见本目录 `issue-draft.md`、最小复现 `min/`（或 `probe_*.cpp`）、查重 `dedup-search.txt`。

## extra probe (probe_adjacent_transform_common_range.cpp (= min/repro_adjacent_transform_common_range.cpp))
ftlc common=1 distinct=0 ; gcc common=0 distinct=1 ; clang common=0 distinct=1
