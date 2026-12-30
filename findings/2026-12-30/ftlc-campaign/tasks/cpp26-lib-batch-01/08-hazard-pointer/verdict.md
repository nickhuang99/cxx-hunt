# 08-hazard-pointer — 拒绝

**Feature**: <hazard_pointer>: Hazard Pointers (FTM)* — P2530R3
**Why introduced**: P2530R3 adds <hazard_pointer> (hazard_pointer_obj_base, hazard_pointer, make_hazard_pointer, add_hazard_pointer_for_cleanup) for lock-free reclamation.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/hazard_pointer.html

## 穿透性用例
- `case.cpp` (positive/penetrating; boundary/negative probe where listed in result.txt).

## 三方结果 (-std=c++26 -O0)
| case | gcc cc/run | clang cc/run (libstdc++11) | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 1/None | 1/None | 1/None | false |

**FTM**: __cpp_lib_hazard_pointer: ftlc/gcc/clang all undefined

**Verdict: 拒绝** — case.cpp (#include <hazard_pointer>): all three reject cc=1 — gcc "hazard_pointer: No such file or directory", clang "'hazard_pointer' file not found", ftlc "'hazard_pointer' file not found". None of the three ships the header. -> 拒绝 (three-way consistent).

> clang 23.1.7 is pinned to the host libstdc++ 11 headers (batch brief). Each result.txt also carries a `CTL for <file>:` line: the same file built by clang-23 against the gcc 16.2.0 libstdc++ headers, to separate a clang-header limitation from a real three-way difference; it is a control, not part of the matrix.
