# issue-draft — std::atomic_ref<T> accepts non-trivially-copyable T and reference types (missing mandate check)

**Repository**: rysana-os/ftlc
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic, x86_64
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)
**Related**: P0019R8 (std::atomic_ref, C++20); #1244 (same missing static_assert for std::atomic<T>, C++11 header) — likely same family, but atomic_ref path is not covered there.

## Summary

`std::atomic_ref<T>` mandates that `T` be trivially copyable (ISO C++20 [atomics.ref.generic.general]/2:
"The program is ill-formed if `is_trivially_copyable_v<T>` is false"; libstdc++ enforces it with a
`static_assert` in `bits/atomic_base.h:1679`). ftlc 0.5.5 accepts `std::atomic_ref<T>` with:
1. a non-trivially-copyable class `T` (user-provided ctor/copy ctor), and
2. a reference type `T = int&` (no `atomic_ref` specialization exists / the program is ill-formed).

gcc 16.2.0 and clang 23.1.7 (GCC16 libstdc++ headers) reject both.

## Minimal repro 1 (`repro_min.cpp`)
```cpp
#include <atomic>
struct NC { NC() {} NC(const NC&) {} int x = 0; };
int main(){ NC n; std::atomic_ref<NC> r(n); return 0; }
```
## Minimal repro 2 (`probe_neg_atomic_ref_ref.cpp`)
```cpp
#include <atomic>
int main(){ int x = 0; std::atomic_ref<int&> r(x); return 0; }
```

## Actual vs expected

| compiler | repro 1 cc | repro 2 cc | note |
|---|---|---|---|
| gcc 16.2.0 | 1 | 1 | `static assertion failed: std::is_trivially_copyable_v<NC>`; `invalid use of incomplete type 'struct std::__atomic_ref_base<int&>'` |
| clang 23.1.7 (GCC16 headers, -latomic) | 1 | 1 | `static_assert` failed; `base class has incomplete type` |
| **ftlc 0.5.5** | **0** | **0** | accepted, binary runs rc=0 |

## Standard reference
- ISO C++20 [atomics.ref.generic.general]/2: "The program is ill-formed if `is_trivially_copyable_v<T>` is false."
  Local draft: `/mnt/sda3/diabloforum/cxx-2026-12-02/atomics.ref.generic.html`.
- cppreference local: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/atomic/atomic_ref.html` ("T — the type of the referenced object; the behavior is undefined if T is not trivially copyable"? see page; libstdc++ static_assert enforces it).
- Positive case (`case.cpp`: fetch_add / exchange / CAS / wait / notify on int) is three-way identical
  (md5 d3f021effb264a42b610e2de53f7acd8), so only the ill-formed-type rejection is missing.

## Environment
- ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8; gcc 16.2.0; clang 23.1.7 (libstdc++ 16.2.0 headers + `-latomic`).
- `-std=c++20 -O0`; ftlc `FTLC_NOCACHE=1`.

## Dedup
`dedup-search.txt` (api.github.com, 2026-12-30): 13 queries, 0 hits for atomic_ref trivially-copyable /
reference-type acceptance. Related open issues: #1359 (atomic<const int>, C++26 cv-qualified — different),
#994 (padding CAS — different), #1358 (address() missing — different), #1298 (atomic<T> padding CAS — different),
#1244 (atomic<T> non-trivially-copyable — same missing check family, but not atomic_ref).
-> new issue candidate (HP to verify before filing).
