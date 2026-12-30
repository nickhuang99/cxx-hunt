# C++20: `from_stream(weekday)` rejects calendar formats that determine the weekday (`%F`, `%Y-%j`)

**Status**: NEW issue candidate (same area as open #768 / #776 but a distinct defect). Family sibling: #10-from_stream_* group (missing overloads) — separate.
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)

## Minimal repro (`repro_min.cpp` in this directory)

```cpp
#include <chrono>
#include <cstdio>
#include <sstream>
using namespace std::chrono;
int main() {
  weekday w{};
  std::istringstream is("2024-03-05");        // a Tuesday
  from_stream(is, "%F", w);
  printf("fail=%d wd=%u\n", (int)is.fail(), w.c_encoding());
  weekday w2{};
  std::istringstream js("2024-065");          // day-of-year 65 of 2024 = 2024-03-05
  from_stream(js, "%Y-%j", w2);
  printf("fail2=%d wd2=%u\n", (int)js.fail(), w2.c_encoding());
}
```

| compiler | cc | output |
|---|---|---|
| gcc 16.2.0 | 0 | `fail=0 wd=2` / `fail2=0 wd2=1` |
| clang 23.1.7 (GCC16 libstdc++) | 0 | `fail=0 wd=2` / `fail2=0 wd2=1` |
| **ftlc 0.5.5** | 0 | **`fail=1 wd=0` / `fail2=1 wd2=0`** |

## Standard basis

- ISO C++20 [time.parse] Table 134: `%F` is "Equivalent to `%Y-%m-%d`", `%j` is the day of the year as a decimal number. Parsing a complete calendar date yields a `year_month_day` → `sys_days` → `weekday` is uniquely determined (libstdc++'s `from_stream(…, weekday&, …)` is `__detail::_Parser<>` with `_ChronoParts::_Weekday` and accepts `%F`).
- [time.cal.wd.nonmembers]/7: "If the parse fails to decode a valid weekday, is.setstate(ios_base::failbit) is called and wd is not modified." A date string does decode a valid weekday (Tuesday = 2), so failbit is wrong.

## Got vs expected

```
expected: fail=0 wd=2 / fail2=0 wd2=1
got:      fail=1 wd=0 / fail2=1 wd2=0
```

## Root cause (ftlc source)

`src/rt/prelude/chrono.hpp:1599` — `__ftl_parse_store(const __ftl_chrono_t& c, long, weekday& x)` reads only `c.wd`, which is set **only** by `%a`/`%A`/`%u`/`%w`; when the input is a date (`%F`, `%Y-%m-%d`, `%Y-%j`, `%G-W%V-%u`) the weekday is never derived from the parsed days. (`__ftl_parsed_days(c, z)` already computes the day count; `weekday(sys_days(days(z)))` gives the value.)

## Proposed fix

In `__ftl_parse_store(…, weekday& x)`: if `c.wd >= 0` use it; else if a complete date is present (`__ftl_parsed_days(c, z)` succeeds) set `x = weekday(sys_days(days(z)))`; also verify consistency when both a date and an explicit weekday flag are given.
