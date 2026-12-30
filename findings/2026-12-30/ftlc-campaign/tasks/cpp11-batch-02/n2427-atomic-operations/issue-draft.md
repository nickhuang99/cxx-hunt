# issue draft · std::atomic<T> accepts a non-trivially-copyable T (missing static_assert)

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++11 -O0`

**Summary**: `std::atomic<T>` requires `T` to be trivially copyable (`[atomics.types.generic]`); libstdc++ enforces it with a `static_assert`. Both GCC 16.2 (gcc's libstdc++ headers) and Clang 23.1.7 (system libstdc++ 11 headers) fire that static_assert; ftlc's embedded library accepts `std::atomic<S>` for a class `S` with user-provided ctor/dtor.

```cpp
// repro_atomic_nontrivial.cpp
#include <atomic>
struct S { int x; S() : x(0) {} ~S() {} };
int main(){ std::atomic<S> a; return 0; }
```

**Expected**: gcc `static assertion failed: std::atomic requires a trivially copyable type`; clang `static assertion failed due to requirement '__is_trivially_copyable(S)': std::atomic requires a trivially copyable type`.

**Got**: ftlc compile rc=0, run rc=0.

**Note**: ftlc's std headers are an embedded mirror, not system libstdc++ — a library-header conformance gap. Positive atomic behavior (`case.cpp`) is identical across the three compilers.

**Repro files**: `repro_atomic_nontrivial.cpp` (minimal), probe `ext_atomic_nontrivial.cpp`.

**Dedup**: see dedup-search.txt — no duplicate found.
