# 06-enumerate-view-iterator — std::ranges::enumerate_view<V>::iterator

**判定**：DIFF
**page**：`ranges/enumerate_view/iterator`（本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/enumerate_view/iterator.html`）
**paper**：P2164R9
**why**：ftlc cc=1: no member function named 'base' in __enumerate_it (cppreference enumerate_view/iterator/base, C++23); gcc=clang run identical

## 三方实测（-std=c++23 -O0；ftlc FTLC_NOCACHE=1）
| | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 909c875ab011b3a7a594260131ef72e8 |
| clang 23.1.7 | 0 | 0 | 909c875ab011b3a7a594260131ef72e8 |
| ftlc 0.5.5 | 1 | not_run | - |

same_out=false

```
[06-enumerate-view-iterator/case] compile: gcc=0 clang=0 ftlc=1
  gcc run_rc=0 md5=909c875ab011b3a7a594260131ef72e8 out=0:aa 1:bb 2:cc 3:dd 4:ee |idx=0 baseoff=0|i=3 at=4/ee diff=2 lt=1 gt=1 eq=1|1 bb|0 0 aa|moved=0/aa left=[aa]|0:aa|
  clang run_rc=0 md5=909c875ab011b3a7a594260131ef72e8 out=0:aa 1:bb 2:cc 3:dd 4:ee |idx=0 baseoff=0|i=3 at=4/ee diff=2 lt=1 gt=1 eq=1|1 bb|0 0 aa|moved=0/aa left=[aa]|0:aa|
  ftlc run=not_run(cc=1)
  ftlc err: /home/nick/workspace/01a2c61a-dbe8-7498-9816-f781494a42d8/findings/2026-12-30/ftlc-campaign/tasks/cpp23-lib-batch-15/06-enumerate-view-iterator/case.cpp:13:61: error: no member function named 'base' in '__enumerate_it<std::string*, true>'
```

**DIFF 详情**：见本目录 `issue-draft.md`、最小复现 `min/`（或 `probe_*.cpp`）、查重 `dedup-search.txt`。

## extra probe (probe_enumerate_iterator_base.cpp (= min/repro_enumerate_iterator_base.cpp))
ftlc cc=1 error: no member function named 'base' in '__enumerate_it<std::string*, true>' ; gcc cc=0 run=0 ; clang cc=0 run=0
