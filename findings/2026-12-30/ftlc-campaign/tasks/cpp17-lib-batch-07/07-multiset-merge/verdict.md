# 07-multiset-merge — 支持

**Feature**: multiset::merge — P0083R3
**Why introduced**: P0083R3 `merge()` on a multiset never collides (duplicates are welcome), so every source node is spliced in; overloads (1)-(4) accept set and multiset sources.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/multiset/merge.html

## 穿透性用例 (case.cpp + probes)
- cppreference page example verbatim: `p.merge(q)` on two `std::multiset<char>`
- boundary: `std::set` source into a `std::multiset` target (overloads (1)/(2))
- rvalue `std::multiset` source (overloads (3)/(4))

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`26284689914d326e642003b3f1fd44da` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — cppreference 示例原样 + set 源重载 + 右值 multiset 源；三方 md5 一致
