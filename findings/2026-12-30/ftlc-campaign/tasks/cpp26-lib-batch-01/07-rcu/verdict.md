# 07-rcu — 拒绝

**Feature**: <rcu>: Read-Copy Update (FTM)* — P2545R4
**Why introduced**: P2545R4 adds <rcu> (std::rcu_obj_base, rcu_domain, rcu_retire, rcu_barrier, rcu_synchronize) for read-copy-update reclamation.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/rcu.html

## 穿透性用例
- `case.cpp` (positive/penetrating; boundary/negative probe where listed in result.txt).

## 三方结果 (-std=c++26 -O0)
| case | gcc cc/run | clang cc/run (libstdc++11) | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 1/None | 1/None | 1/None | false |

**FTM**: __cpp_lib_rcu: ftlc/gcc/clang all undefined

**Verdict: 拒绝** — case.cpp (#include <rcu>): all three reject cc=1 — gcc "rcu: No such file or directory", clang "'rcu' file not found", ftlc "'rcu' file not found". No standard library on this host ships <rcu> yet (three-way not implemented); ftlc has no __cpp_lib_rcu. -> 拒绝 (three-way consistent).

> clang 23.1.7 is pinned to the host libstdc++ 11 headers (batch brief). Each result.txt also carries a `CTL for <file>:` line: the same file built by clang-23 against the gcc 16.2.0 libstdc++ headers, to separate a clang-header limitation from a real three-way difference; it is a control, not part of the matrix.
