# 19-adjacent-transform-view-sentinel-operator-minus — adjacent_transform_view<V,F,N>::sentinel operator-

**判定**：DIFF
**page**：`ranges/adjacent_transform_view/sentinel/operator-`（本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/adjacent_transform_view/sentinel/operator-.html`）
**paper**：P2321R2
**why**：same common_range modeling divergence; sentinel op- values identical -> draft

## 三方实测（-std=c++23 -O0；ftlc FTLC_NOCACHE=1）
| | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 6b1c775537b71459d6129c4754d0a582 |
| clang 23.1.7 | 0 | 0 | 6b1c775537b71459d6129c4754d0a582 |
| ftlc 0.5.5 | 0 | 0 | f42f29664cd1eea40d681e35b64739e2 |

same_out=false

```
[19-adjacent-transform-view-sentinel-operator-minus/case] compile: gcc=0 clang=0 ftlc=0
  gcc run_rc=0 md5=6b1c775537b71459d6129c4754d0a582 out=distinct=1 common=0 5 -5 4 5|7 14 23 34 47 |
  clang run_rc=0 md5=6b1c775537b71459d6129c4754d0a582 out=distinct=1 common=0 5 -5 4 5|7 14 23 34 47 |
  ftlc run_rc=0 md5=f42f29664cd1eea40d681e35b64739e2 out=distinct=0 common=1 5 -5 4 5|7 14 23 34 47 |
```

**DIFF 详情**：见本目录 `issue-draft.md`、最小复现 `min/`（或 `probe_*.cpp`）、查重 `dedup-search.txt`。

## extra probe (probe_adjacent_transform_sentinel_minus.cpp (= min/repro_adjacent_transform_sentinel_minus.cpp))
ftlc common=1 distinct=0 ; gcc common=0 distinct=1 ; clang common=0 distinct=1
