# 10-shared-mutex — 支持

**Feature**: std::shared_mutex (untimed) (FTM)* — N4508
**Why introduced**: A reader/writer mutex that lets many threads share ownership simultaneously while a writer takes exclusive ownership, so read-heavy shared data does not need a general mutex; the untimed form (no *_for/*_until) is the minimal standard interface.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/shared_mutex.html — std::shared_mutex (since C++17): lock/unlock/try_lock, lock_shared/unlock_shared/try_lock_shared; non-copyable/non-movable.

## 穿透性用例 (case.cpp)
- type traits: not copy-constructible, not move-constructible;
- manual exclusive lock then a second thread's try_lock() must fail (0), same while a reader holds lock_shared() (0/0);
- concurrent readers (4 threads x 200 iterations, shared_lock) and one writer (200 unique_lock increments) end at final=205 and shared reads see 410;
- lock_guard / unique_lock / shared_lock all used with it.

## 三方结果 (-std=c++17 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `3cdb7e07a449da9a482f57a59688c361` |

Stdout (all three): `shared_mutex final=205 shared=410 try=0/0`

**Verdict: 支持** — Recorded behavior: reader/writer semantics, try_lock refusal while exclusive-locked or shared-locked, and lock_guard/unique_lock/shared_lock all behave identically on all three (md5 3cdb7e07a449da9a482f57a59688c361). Feature-test macro __cpp_lib_shared_mutex is absent in ftlc -dM output (known #701: missing FTM macros; the feature itself works) — noted, not a new issue.
