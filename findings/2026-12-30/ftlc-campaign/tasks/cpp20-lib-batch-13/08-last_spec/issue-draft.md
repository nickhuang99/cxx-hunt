# [draft for HP review] std::chrono::last_spec has no explicit default constructor — copy-initialization `last_spec s = {};` is accepted (should be ill-formed) and is_aggregate<last_spec> is true

Version: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed89a7cdd3d308a9ba25953f9fbec10
Standard: -std=c++20 -O0
Reference: ISO C++20 [time.cal.last] / cppreference `cpp/chrono/last_spec` (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/last_spec.html ; ISO draft: /mnt/sda3/diabloforum/cxx-2026-12-02/time.cal.last.html)

## Standard

[time.cal.last] p1:
```cpp
namespace std::chrono {
  struct last_spec {
    explicit last_spec() = default;
  };
}
```
With an explicit user-declared default constructor, `last_spec s = {};` (copy-initialization) is ill-formed, and `std::is_aggregate_v<last_spec>` is false.

## Reproducer (repro_min.cpp)

```cpp
#include <chrono>
int main(){ std::chrono::last_spec s = {}; (void)s; return 0; }
```

## Actual

```
$ FTLC_NOCACHE=1 ftlc -std=c++20 -O0 repro_min.cpp -o out   # cc=0 (accepted), runs, rc=0
```
ftlc declares `struct last_spec {};` (src/rt/prelude/chrono.hpp:457) — no defaulted constructor at all.
Companion probe (probe_aggr.cpp): `static_assert(!std::is_aggregate_v<std::chrono::last_spec>)` fails under ftlc (cc=1), passes gcc/clang (cc=0).

## Expected

gcc 16.2.0: cc=1 `converting to 'std::chrono::last_spec' from initializer list would use explicit constructor`
clang 23.1.7: cc=1 `chosen constructor is explicit in copy-initialization`
is_aggregate<last_spec> = false in both.

## Impact

Low (last_spec is a tag type); but the missing explicit ctor also makes last_spec an aggregate, so concepts/SFINAE that test constructibility or aggregate-ness see a different type than the standard specifies. Related: #1234 (is_aggregate family, opposite direction), #701 (FTM — unrelated to this).
