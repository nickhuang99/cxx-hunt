# Issue draft — std::tuple_size<std::make_index_sequence<N>> accepted under -std=c++14 (C++26 [intseq.binding] specialization leaks into C++14)

- **Project**: rysana-os/ftlc
- **Version**: ftlc 0.5.5 (x64-linux); source HEAD `04df8fc49ed8`
- **Standard**: `-std=c++14 -O0` (same at c++17/c++23; gcc accepts at `-std=c++26`, clang 23.1.7 with libstdc++ 11 still rejects)
- **Category**: DIFF (gcc 16.2.0 = clang 23.1.7 reject; ftlc accepts)
- **Feature**: 13-integer-sequence — std::integer_sequence (N3658)

## Summary

`std::tuple_size` has a specialization for `std::integer_sequence<T, Values...>` only since
**C++26** ([intseq.binding], P2590R2/P1072R10-era bindings). Under `-std=c++14` the primary template
is incomplete and the query is ill-formed. ftlc accepts it:

```cpp
// probe_tuple_size_integer_sequence.cpp
#include <utility>
#include <tuple>
static_assert(std::tuple_size<std::make_index_sequence<4>>::value == 4, "ts");
int main() { return 0; }
```

| compiler | compile rc | output |
|---|---|---|
| gcc 16.2.0 `-std=c++14` | 1 (`incomplete type 'std::tuple_size<std::integer_sequence<long unsigned int, 0, 1, 2, 3> >' used in nested name specifier`) | not_run |
| clang 23.1.7 `-std=c++14` | 1 (`implicit instantiation of undefined template 'std::tuple_size<std::integer_sequence<unsigned long, 0, 1, 2, 3>>'`) | not_run |
| ftlc 0.5.5 `-std=c++14` | **0** | run rc=0 |

The positive N3658 surface (`case.cpp`: integer_sequence/index_sequence/make_integer_sequence/
make_index_sequence/index_sequence_for/size/value_type/pack expansion) is byte-identical on all
three (md5 67946f5f) and the FTM `__cpp_lib_integer_sequence=201304L` matches.

gcc accepts the probe at `-std=c++26`; clang 23.1.7 with libstdc++ 11 does not. The ftlc prelude
(`src/rt/prelude/type_traits.hpp:318-321`) defines `tuple_size<T>` generically via
`__ftl_tuple_like<T>` and treats `integer_sequence` as tuple-like unconditionally, with no standard
mode gate.

## Expected

Under C++14/17/20/23: `std::tuple_size<std::integer_sequence<...>>` has no definition → compile error.

## Dedup

See `dedup-search.txt`: all `tuple_size integer_sequence` / `integer_sequence` queries total 0. No
duplicate. Same std-mode leak shape as open #1233 (pair-from-tuple). Candidate for HP review.
