# 17-multimap-extract — 支持

**Feature**: multimap::extract — P0083R3
**Why introduced**: P0083R3 extract for the duplicate-key map: unlink the node and mutate its key via `nh.key()`, then insert it back; a missing key gives an empty handle.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/multimap/extract.html

## 穿透性用例 (case.cpp + probes)
- cppreference page example verbatim (extract 1 → `nh.key() = 4` → insert back)
- boundary: duplicate keys — `extract(5)` removes the first equivalent element only (`count(5)` 3→2)
- `extract(missing)` → empty handle

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`8d3ea40c4a99c92889524f4d3e01d7e2` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — cppreference 示例原样 + 重复键只取第一个 + 缺失键空句柄；三方 md5 一致
