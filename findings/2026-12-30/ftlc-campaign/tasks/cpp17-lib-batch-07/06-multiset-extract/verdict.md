# 06-multiset-extract — 支持

**Feature**: multiset::extract — P0083R3
**Why introduced**: P0083R3 node handle for the duplicate-key container: `extract(key)` takes the FIRST equivalent element, `extract(position)` removes the referenced one, and a missing key yields an empty handle.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/multiset/extract.html

## 穿透性用例 (case.cpp + probes)
- cppreference page example verbatim (extract, mutate key via `nh.value()`, insert back)
- boundary: three duplicate 7s — `extract(7)` removes exactly one, `count(7)` drops 3→2
- `extract(iterator)` on a duplicate position, and `extract(missing)` → empty handle

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`15a2bc1f23591a7c5987089316b6a1ff` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — cppreference 示例原样 + 重复键只取第一个 + iterator 重载 + 缺失键空句柄；三方 md5 一致
