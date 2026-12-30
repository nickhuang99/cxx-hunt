# issue draft · C++20 std::chrono::clock_cast accepts an ambiguous conversion (missing "unique best conversion" mandate)

- **Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
- **Host**: Linux 5.15.0-185-generic
- **Standard**: C++20, `-std=c++20 -O0`

## Summary
`std::chrono::clock_cast<Dest>(t)` must be ill-formed when more than one clock-time-conversion path is
well-formed and equally good ([time.clock.cast.fn]/2: Mandates — "Among the well-formed clock time
conversion expressions from the above list, there is a unique best expression"). GCC 16.2.0 and Clang 23.1.7
(libstdc++ 16.2.0 headers) reject it with a static assertion; ftlc accepts it and silently picks one path.

## Repro (repro_min.cpp)
```cpp
#include <chrono>
#include <cstdio>
using namespace std::chrono;
struct src_clock {
  using rep=long; using period=std::ratio<1>; using duration=std::chrono::duration<rep,period>;
  using time_point=std::chrono::time_point<src_clock>;
  static constexpr bool is_steady=false;
  static time_point now() noexcept { return {}; }
  template<class D> static std::chrono::time_point<system_clock,D> to_sys(const std::chrono::time_point<src_clock,D>&){return {};}
  template<class D> static std::chrono::time_point<utc_clock,D> to_utc(const std::chrono::time_point<src_clock,D>&){return {};}
};
struct dst_clock {
  using rep=long; using period=std::ratio<1>; using duration=std::chrono::duration<rep,period>;
  using time_point=std::chrono::time_point<dst_clock>;
  static constexpr bool is_steady=false;
  static time_point now() noexcept { return {}; }
  template<class D> static std::chrono::time_point<dst_clock,D> from_sys(const std::chrono::time_point<system_clock,D>&){return {};}
  template<class D> static std::chrono::time_point<dst_clock,D> from_utc(const std::chrono::time_point<utc_clock,D>&){return {};}
};
int main(){
  auto t = src_clock::now();
  auto x = clock_cast<dst_clock>(t);  // both paths well-formed => program ill-formed [time.clock.cast.fn]
  std::printf("%lld\n",(long long)x.time_since_epoch().count());
}
```
## Commands and result
```
ftlc -std=c++20 -O0 repro_min.cpp -o a && ./a   -> ftlc_cc=0, prints 0
g++  -std=c++20 -O0 repro_min.cpp -o a          -> gcc_cc=1  error: static assertion failed: clock_cast requires a unique best conversion, but conversion is possible via system_clock and also viautc_clock  (libstdc++ <chrono>:452)
clang-23 -std=c++20 -O0 (gcc16 headers) ..., -lstdc++ -> clang_cc=1 same static assertion
```
## Expected
Ill-formed (rejected) because conversion is possible via system_clock and also via utc_clock — GCC/Clang both reject.

## Got
ftlc compiles with exit 0 and runs (prints 0), silently choosing one conversion path.
Likely same family as the general static_assert laxness (#410 / #888 / #925 / #1223) but the missing chrono mandate is not covered by any of them; no clock_cast issue exists (dedup-search.txt: 0 hits).

## Suggested ftlc source location
src/rt/prelude/chrono.hpp:925-935 — the `clock_cast` chain uses `if constexpr ... else if constexpr ... else` without the uniqueness check ([time.clock.cast.fn]/2).
