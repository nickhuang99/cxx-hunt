# 13-queue-deduction-guides — 支持

**Feature**: Deduction guides (std::queue) — P0433R2
**Why introduced**: P0433R2 gave the container adaptors a guide that deduces both `value_type` and the underlying container from a single container argument: `queue(Container) -> queue<typename Container::value_type, Container>` (plus the allocator overload).
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/queue/deduction_guides.html

## 穿透性用例 (case.cpp + probes)
- guide (1) from `std::deque<int>` and from `std::list<int>` — both deduce queue<int, Container>
- rvalue container argument
- guide (2) `queue(container, allocator)`

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`b1cf15297b924e870b609b177b4ef36a` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — deque/list 底层容器推导、右值容器、allocator 重载；三方 md5 一致
