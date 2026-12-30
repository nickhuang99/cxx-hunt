# issue-draft — P0528R3: std::atomic<T>::compare_exchange_strong compares padding bytes of a struct with padding

**Repository**: rysana-os/ftlc
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic, x86_64
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)
**Related**: P0528R3 (Atomic Compare-And-Exchange with padding bits, C++20); issue #994 (covers the std::atomic_ref path — this report is the std::atomic<T> path, which #994 does not mention)

## Summary
P0528R3 changed [atomics.types.operations] so `compare_exchange_weak/strong` on `std::atomic<T>` compares the VALUE representation; padding bits that do not participate in the value must not cause failure. ftlc 0.5.5 compares the full object representation (padding included), so a CAS on a struct with padding spuriously fails when the padding bytes differ. gcc 16.2.0 and clang 23.1.7 (libstdc++ 16) succeed.

## Minimal repro (`min/min.cpp`)
```cpp
#include <atomic>
#include <cstdio>
struct Padded { char a; int b; };
int main() {
    Padded x{}; x.a = 7; x.b = 0x12345678;
    Padded y = x;
    unsigned char* p = reinterpret_cast<unsigned char*>(&y);
    for (int i = 1; i < 4; ++i) p[i] = 0xAB;   // different padding, same value
    std::atomic<Padded> at(x);
    Padded e = x;
    unsigned char* pe = reinterpret_cast<unsigned char*>(&e);
    for (int i = 1; i < 4; ++i) pe[i] = 0xCD;
    bool ok = at.compare_exchange_strong(e, y);
    std::printf("cas=%d\n", int(ok));
}
```

## Actual vs expected
| compiler | compile rc | run output |
|---|---|---|
| gcc 16.2.0 | 0 | `cas=1` |
| clang 23.1.7 (gcc16 headers, -latomic) | 0 | `cas=1` |
| **ftlc 0.5.5** | 0 | **`cas=0`** |

Wider case (`case.cpp`, prints state): ftlc `cas=0 a=7 b=12345678 lockfree=1` (md5 e7551ff7733d0065d9c003267f49b5cb) vs gcc/clang `cas=1 a=7 b=12345678 lockfree=1` (md5 ff80ae7209af98ee356a347dc60f7097).

Secondary repro `min_atomicref10.cpp` (`std::atomic_ref<X>` on a memset-differing padded struct): ftlc `0 3 4` vs gcc/clang `1 5 6` — same symptom through atomic_ref; the atomic_ref path is already issue #994 item 2.

## Standard reference
- cppreference (local mirror) `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/atomic/atomic/compare_exchange.html` — "The comparison is bitwise (similar to `std::memcmp`), padding bits are not compared".
- P0528R3 "Atomic Compare-And-Exchange with padding bits" ([atomics.types.operations] para).

## Environment
- ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8; gcc 16.2.0; clang 23.1.7 (libstdc++ 16 headers + `-latomic`).
- `-std=c++20 -O0`; ftlc `FTLC_NOCACHE=1`.

## Dedup
`dedup-search.txt` (api.github.com, 2026-12-30): 5 queries total_count 0 for padding compare_exchange / P0528R3; `author:nickhuang99 atomic` gives #1244/#1293 (unrelated); `#994` covers only atomic_ref (item 2, same repro as min_atomicref10.cpp).
Not found for std::atomic<T> -> new issue candidate (HP to verify before filing).
