# 20-multimap-merge-edge — 支持

**Feature**: merge (std::multimap, second row of the same page) — P0083R3
**Why introduced**: Second table row for the same page: multimap merge never collides, pointers stay valid, and an empty or rvalue source behaves as specified.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/multimap/merge.html

## 穿透性用例 (case.cpp + probes)
- multimap→multimap merge: everything transfers, node pointer stays valid
- boundary: empty source leaves the target untouched
- boundary: rvalue source `std::multimap<int,std::string>{{3,"d"}}`

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`ab1ad6e59c3e97766d1b9269e5feec9b` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — 指针稳定、空源、右值源三种边界；三方 md5 一致
