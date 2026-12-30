# 06-chrono-hash — DIFF

**Feature**: Hashing support for std::chrono value classes (FTM)* — P2592R3
**Why introduced**: P2592R3 adds std::hash specializations for chrono types (duration, time_point, day/month/year/weekday/year_month_day/sys_days/zoned_time ...) so they can be held in unordered containers.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year_month_day/hash.html ; /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/duration/hash.html

## 穿透性用例
- `case.cpp` (positive/penetrating) + `min_chrono_hash.cpp` (minimal repro / negative probe).

## 三方结果 (-std=c++26 -O0)
| case | gcc cc/run | clang cc/run (libstdc++11) | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 1/None | 1/None | false |
| min_chrono_hash.cpp | 0/0 | 1/None | 1/None | false |

**FTM**: __cpp_lib_chrono: ftlc=201907L gcc=202306L clang=201611L (libstdc++11)

**Verdict: DIFF** — case.cpp + min_chrono_hash.cpp: gcc cc=0 run=0 "d=1 dur=1 tp=1 ty=1". ftlc cc=1 "std::hash has no specialization for std::chrono::time_point<system_clock, duration<long, ratio<86400,1>>>" (sys_days; same for duration). clang 23.1.7 cc=1 (libstdc++11 lacks the hash specializations); control clang+gcc16 headers cc=0 same as gcc -> gcc==clang(control)!=ftlc.

> clang 23.1.7 is pinned to the host libstdc++ 11 headers (batch brief). Each result.txt also carries a `CTL for <file>:` line: the same file built by clang-23 against the gcc 16.2.0 libstdc++ headers, to separate a clang-header limitation from a real three-way difference; it is a control, not part of the matrix.
