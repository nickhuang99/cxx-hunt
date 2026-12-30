# C++20: `from_stream` overloads for `utc_time`, `tai_time`, `gps_time` and `file_time` are missing (rejects-valid)

**Status**: NEW issue candidate. Four feature pages, one root cause: 08 from_stream(utc_time) · 09 from_stream(tai_time) · 10 from_stream(gps_time) · 11 from_stream(file_time).
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)

## Minimal repro (`repro_min.cpp` in this directory; analogous files in 08/09/10)

```cpp
#include <chrono>
#include <sstream>
int main() {
  std::chrono::file_time<std::chrono::seconds> t;
  std::istringstream is("2024-03-05 12:00:00");
  std::chrono::from_stream(is, "%F %T", t);
  return is.fail() ? 1 : 0;
}
```

| compiler | utc_time | tai_time | gps_time | file_time |
|---|---|---|---|---|
| gcc 16.2.0 | cc=0, t=1709640027 | cc=0, t=2088331200 | cc=0, t=1393675200 | cc=0, t=-4728024000 |
| clang 23.1.7 (GCC16 libstdc++) | cc=0, same | cc=0, same | cc=0, same | cc=0, same |
| **ftlc 0.5.5** | **cc=1** | **cc=1** | **cc=1** | **cc=1** |

ftlc error for this row: `error: no matching function for call to 'from_stream(std::basic_istringstream<char>, const char[6], std::chrono::time_point<std::chrono::file_clock, std::chrono::duration<long, std::ratio<1, 1> > >&, ...)'` — the only candidate (`template <class T> from_stream` constrained on `__ftl_parse_store`) has an unsatisfied requires-clause. `is >> parse("%F %T", t)` fails the same way ([time.parse]: the manipulator is constrained on `from_stream` being well-formed).

## Standard basis

- ISO C++20 [time.clock.file.nonmembers]/2; also [time.clock.utc.nonmembers]/3, [time.clock.tai.nonmembers]/3, [time.clock.gps.nonmembers]/3, [time.clock.file.nonmembers]/2.
- cppreference local mirror: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/file_clock/from_stream.html`.
- ISO draft local: `/mnt/sda3/diabloforum/cxx-2026-12-02/time.clock.file.nonmembers.html`.

## Root cause (ftlc source)

`src/rt/prelude/chrono.hpp:1578-1590` defines `__ftl_parse_store` only for `time_point<system_clock, D>` and `time_point<local_t, D>`; there is no overload for `time_point<utc_clock|tai_clock|gps_clock|file_clock, D>`. `from_stream` (line 1622) is constrained on `__ftl_parse_store(c, 0L, x)` being well-formed, so the four clock time points are SFINAE'd out while `sys_time`/`local_time` parse fine. The clocks themselves are implemented (batch-08: utc_clock/tai_clock/gps_clock/file_clock 支持) — only the parsing leg is missing.

## Proposed fix

Add `__ftl_parse_store` overloads:
- `utc_clock` / `tai_clock` / `gps_clock`: parse to `sys_time` honoring `%z`, convert via `utc_clock::from_sys` / `tai_clock::from_utc` / `gps_clock::from_utc`;
- `file_clock`: parse to `sys_time` then `file_clock::from_sys`.
Then the existing `from_stream` constraint and `parse` manipulator pick them up with no other change.
