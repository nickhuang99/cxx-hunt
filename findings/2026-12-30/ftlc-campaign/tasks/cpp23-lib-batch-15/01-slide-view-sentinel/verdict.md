# 01-slide-view-sentinel — std::ranges::slide_view<V>::sentinel

**判定**：DIFF
**page**：`ranges/slide_view/sentinel`（本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/slide_view/sentinel.html`）
**paper**：P2443R1
**why**：non-common forward base (FwdRange): slide_view common_range ftlc=1 vs gcc=clang=0 (same class as #833/#1367 family; slide_view not listed there) -> draft

## 三方实测（-std=c++23 -O0；ftlc FTLC_NOCACHE=1）
| | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 93748f6d19c7337a363ebc77b9c939c9 |
| clang 23.1.7 | 0 | 0 | 93748f6d19c7337a363ebc77b9c939c9 |
| ftlc 0.5.5 | 0 | 0 | 8e460ff346c1cbaae960c2d2f9c182e8 |

same_out=false

```
[01-slide-view-sentinel/case] compile: gcc=0 clang=0 ftlc=0
  gcc run_rc=0 md5=93748f6d19c7337a363ebc77b9c939c9 out=base common=0 sized=0 slide_common=0 1;2;3;4;5; n=5 end_eq=1 1|[12][23][34][45][56]|
  clang run_rc=0 md5=93748f6d19c7337a363ebc77b9c939c9 out=base common=0 sized=0 slide_common=0 1;2;3;4;5; n=5 end_eq=1 1|[12][23][34][45][56]|
  ftlc run_rc=0 md5=8e460ff346c1cbaae960c2d2f9c182e8 out=base common=0 sized=0 slide_common=1 1;2;3;4;5; n=5 end_eq=1 1|[12][23][34][45][56]|
```

**DIFF 详情**：见本目录 `issue-draft.md`、最小复现 `min/`（或 `probe_*.cpp`）、查重 `dedup-search.txt`。

## extra probe (probe_slide_common_range.cpp (= min/repro_slide_common_range.cpp))
ftlc cc=0 run=0 out=common=1 ; gcc cc=0 run=0 out=common=0 ; clang cc=0 run=0 out=common=0
