# 05-values-view-views-values — std::ranges::values_view, std::views::values

**判定**：DIFF
**page**：`ranges/values_view`（本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/values_view.html`）
**paper**：P0896R4
**why**：case agrees; probe_values_view_nonview: std::ranges::values_view<std::map<int,int>> accepted by ftlc (cc=0) but rejected by gcc/clang (view<V> constraint) -> draft

## 三方实测（-std=c++23 -O0；ftlc FTLC_NOCACHE=1）
| | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 3cd57013f667f342232a2586a1cb3a66 |
| clang 23.1.7 | 0 | 0 | 3cd57013f667f342232a2586a1cb3a66 |
| ftlc 0.5.5 | 0 | 0 | 3cd57013f667f342232a2586a1cb3a66 |

same_out=true

```
[05-values-view-views-values/case] compile: gcc=0 clang=0 ftlc=0
  gcc run_rc=0 md5=3cd57013f667f342232a2586a1cb3a66 out=a!b!c! b! sz=3|a!|sum=4 keys0=1|named=a! n=3|empty=1|
  clang run_rc=0 md5=3cd57013f667f342232a2586a1cb3a66 out=a!b!c! b! sz=3|a!|sum=4 keys0=1|named=a! n=3|empty=1|
  ftlc run_rc=0 md5=3cd57013f667f342232a2586a1cb3a66 out=a!b!c! b! sz=3|a!|sum=4 keys0=1|named=a! n=3|empty=1|
```

**DIFF 详情**：见本目录 `issue-draft.md`、最小复现 `min/`（或 `probe_*.cpp`）、查重 `dedup-search.txt`。

## extra probe (probe_values_view_nonview.cpp (= min/repro_values_view_nonview.cpp))
ftlc cc=0 ; gcc cc=1 (constraint failure for class template 'elements_view' [with _Vp = std::map<int,int>], ranges:4706) ; clang cc=1 (same)
