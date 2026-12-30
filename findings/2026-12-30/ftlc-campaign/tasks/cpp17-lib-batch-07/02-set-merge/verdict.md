# 02-set-merge — 支持

**Feature**: set::merge — P0083R3
**Why introduced**: P0083R3 also added `merge()`: splice every node of a compatible source container into *this using *this\ its comparator, leaving colliding nodes in the source, with no element copies or moves.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/set/merge.html

## 穿透性用例 (case.cpp + probes)
- cppreference page example verbatim: `p.merge(q)` on two `std::set<char>`
- boundary: `std::multiset` source into a `std::set` — colliding keys stay in the source
- rvalue source overload (2)/(4): `c.merge(std::set<int>{4,7,5})`

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`a8856c63ec87efb392b0b1b87237e383` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — cppreference 示例原样 + multiset 源冲突键留在源 + 右值源重载；三方 md5 一致
