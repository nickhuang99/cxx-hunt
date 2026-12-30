# 14-adjacent-view-sentinel-operator-minus — adjacent_view<V,N>::sentinel operator-

**判定**：DIFF
**page**：`ranges/adjacent_view/sentinel/operator-`（本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/adjacent_view/sentinel/operator-.html`）
**paper**：P2321R2
**why**：same common_range modeling divergence (ftlc common=1 vs 0); sentinel/iterator operator- values identical -> draft

## 三方实测（-std=c++23 -O0；ftlc FTLC_NOCACHE=1）
| | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 5e24b402a158c31b5a62ea8ca88bb311 |
| clang 23.1.7 | 0 | 0 | 5e24b402a158c31b5a62ea8ca88bb311 |
| ftlc 0.5.5 | 0 | 0 | 12636dac04d626e0b5437eaaa4199ae2 |

same_out=false

```
[14-adjacent-view-sentinel-operator-minus/case] compile: gcc=0 clang=0 ftlc=0
  gcc run_rc=0 md5=5e24b402a158c31b5a62ea8ca88bb311 out=distinct=1 common=0 d=5 -5|d2=3 4|5|
  clang run_rc=0 md5=5e24b402a158c31b5a62ea8ca88bb311 out=distinct=1 common=0 d=5 -5|d2=3 4|5|
  ftlc run_rc=0 md5=12636dac04d626e0b5437eaaa4199ae2 out=distinct=0 common=1 d=5 -5|d2=3 4|5|
```

**DIFF 详情**：见本目录 `issue-draft.md`、最小复现 `min/`（或 `probe_*.cpp`）、查重 `dedup-search.txt`。

## extra probe (probe_adjacent_sentinel_minus.cpp (= min/repro_adjacent_sentinel_minus.cpp))
ftlc common=1 distinct=0 ; gcc common=0 distinct=1 ; clang common=0 distinct=1
