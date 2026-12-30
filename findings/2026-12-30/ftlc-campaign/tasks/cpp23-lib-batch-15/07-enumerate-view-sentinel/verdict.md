# 07-enumerate-view-sentinel — std::ranges::enumerate_view<V>::sentinel

**判定**：DIFF
**page**：`ranges/enumerate_view/sentinel`（本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/enumerate_view/sentinel.html`）
**paper**：P2164R9
**why**：known #1367, no new issue: enumerate_view common_range ftlc=1 vs gcc=clang=0 on non-sized forward base; sentinel op==/op- values agree

## 三方实测（-std=c++23 -O0；ftlc FTLC_NOCACHE=1）
| | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | ae48ccee057e27bf44e62dc52f3308bd |
| clang 23.1.7 | 0 | 0 | ae48ccee057e27bf44e62dc52f3308bd |
| ftlc 0.5.5 | 0 | 0 | bd7b10f43e63fe4329554453d15ec02f |

same_out=false

```
[07-enumerate-view-sentinel/case] compile: gcc=0 clang=0 ftlc=0
  gcc run_rc=0 md5=ae48ccee057e27bf44e62dc52f3308bd out=distinct=1 common=0 dist=5 001 5 -5|at2=2 d=3 0:10 1:20 2:30 3:40 4:50 eq_end=1|
  clang run_rc=0 md5=ae48ccee057e27bf44e62dc52f3308bd out=distinct=1 common=0 dist=5 001 5 -5|at2=2 d=3 0:10 1:20 2:30 3:40 4:50 eq_end=1|
  ftlc run_rc=0 md5=bd7b10f43e63fe4329554453d15ec02f out=distinct=0 common=1 dist=5 001 5 -5|at2=2 d=3 0:10 1:20 2:30 3:40 4:50 eq_end=1|
```

**DIFF 详情**：见本目录 `issue-draft.md`、最小复现 `min/`（或 `probe_*.cpp`）、查重 `dedup-search.txt`。

## extra probe (probe_enumerate_common_range.cpp (= min/repro_enumerate_common_range.cpp))
ftlc cc=0 run=0 out=common=1 ; gcc cc=0 run=0 out=common=0 ; clang cc=0 run=0 out=common=0 (known #1367)
