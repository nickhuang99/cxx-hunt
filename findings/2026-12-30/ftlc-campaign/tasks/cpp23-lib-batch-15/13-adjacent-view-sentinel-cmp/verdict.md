# 13-adjacent-view-sentinel-cmp — adjacent_view<V,N>::sentinel operator==

**判定**：DIFF
**page**：`ranges/adjacent_view/sentinel/operator_cmp`（本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/adjacent_view/sentinel/operator_cmp.html`）
**paper**：P2321R2
**why**：non-common base NCRange: adjacent_view common_range ftlc=1 vs gcc=clang=0 (sentinel not distinct; #833/#1367 family) -> draft

## 三方实测（-std=c++23 -O0；ftlc FTLC_NOCACHE=1）
| | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | c60ed9bb2e4b41c926a26de2fdb9aa74 |
| clang 23.1.7 | 0 | 0 | c60ed9bb2e4b41c926a26de2fdb9aa74 |
| ftlc 0.5.5 | 0 | 0 | fede6684e6c64f0c535b5027528e7beb |

same_out=false

```
[13-adjacent-view-sentinel-cmp/case] compile: gcc=0 clang=0 ftlc=0
  gcc run_rc=0 md5=c60ed9bb2e4b41c926a26de2fdb9aa74 out=distinct=1 common=0 001 12;23;34;45;end_eq=1 d=4|
  clang run_rc=0 md5=c60ed9bb2e4b41c926a26de2fdb9aa74 out=distinct=1 common=0 001 12;23;34;45;end_eq=1 d=4|
  ftlc run_rc=0 md5=fede6684e6c64f0c535b5027528e7beb out=distinct=0 common=1 001 12;23;34;45;end_eq=1 d=4|
```

**DIFF 详情**：见本目录 `issue-draft.md`、最小复现 `min/`（或 `probe_*.cpp`）、查重 `dedup-search.txt`。

## extra probe (probe_adjacent_common_range.cpp (= min/repro_adjacent_common_range.cpp))
ftlc common=1 distinct=0 ; gcc common=0 distinct=1 ; clang common=0 distinct=1
