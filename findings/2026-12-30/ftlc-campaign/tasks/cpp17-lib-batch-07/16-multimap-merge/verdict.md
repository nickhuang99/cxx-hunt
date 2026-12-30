# 16-multimap-merge — 支持

**Feature**: multimap::merge — P0083R3
**Why introduced**: P0083R3 merge for the duplicate-key map: splices every node of a compatibly-specialised map/multimap into *this; a multimap target never collides.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/multimap/merge.html

## 穿透性用例 (case.cpp + probes)
- cppreference page example verbatim (ma/mb into u)
- boundary: `std::map` source into a `std::multimap` target — every key transfers, duplicates accumulate
- resulting sizes and count(1)==3

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`ba4d74965138c0b63918e97a3263fdb0` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — cppreference 示例原样 + map 源合并到 multimap + 计数；三方 md5 一致
