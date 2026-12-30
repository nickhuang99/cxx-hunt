# 16-chrono-calendar-tz — ftlc-unsupported

**Feature**: Calendar and Time zone (FTM)* — P0355R7
**Why introduced**: P0355R7 adds the <chrono> calendar types (year_month_day, weekday, sys_days, last) and time-zone support (locate_zone, current_zone, zoned_time) to C++20.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year_month_day.html

## 穿透性用例
- `case.cpp` (calendar half): year_month_day{2026,12,30}, sys_days conversion, year_month_day_last with `last`, weekday — all three identical.
- `probe_timezone.cpp` (time-zone half): locate_zone("Asia/Shanghai") + zoned_time local-time conversion. gcc 16.2.0 works (local_secs=28800); ftlc 0.5.5 compiles but ABORTS at run time with `FTLC does not support time zones other than UTC ("Asia/Shanghai")`; clang 23.1.7 (libstdc++ 11 headers) has no locate_zone at all.
- Verdict ftlc-unsupported: ftlc itself states the limitation (documented, runtime abort — not a silent wrong answer).

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |
| probe_timezone.cpp | 0/0 | 1/None | 0/-6 | false |

Stdout (case.cpp, all three): `ymd=2026-12-30 ok=1 days=20817 lastday=29 wd=3`

**Verdict: ftlc-unsupported** — see result.txt for exact per-compiler stderr first line + md5s.
