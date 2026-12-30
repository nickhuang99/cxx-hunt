# issue-draft — std::vector/std::string iterators are raw pointers: sentinel_for wrong, type identity leaks

**Repository**: rysana-os/ftlc
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic, x86_64
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)
**Related**: #650 (span::const_iterator alias), docs/differences.md line 87 (`rbegin()` returns own type) — same area (iterator type identity) but does not cover this.

## Summary

In ftlc 0.5.5, `std::vector<int>::iterator` is **the same type as `int*`** (and
`std::string::iterator` is `char*`): `std::is_same_v<std::vector<int>::iterator, int*>` is `true`,
and `std::iterator_traits<std::vector<int>::iterator>` is identical to `std::iterator_traits<int*>`.
gcc 16.2.0 / clang 23.1.7 use `__gnu_cxx::__normal_iterator<int*, vector<int>>` (a class type).

Consequences observed in this batch:
1. `std::sentinel_for<Snt, std::vector<int>::iterator>` is **true** in ftlc when `Snt` is only
   equality-comparable with `int*` (`ptr == Snt`, `Snt == ptr`), while gcc/clang correctly answer
   **false** — `[iterator.concept.sentinel]` requires `weakly-equality-comparable-with<S, I>`, which
   needs `I == S` to be a valid expression for the *actual* iterator type; a
   `__normal_iterator` does not convert to `int*`, and there is no `operator==(iterator, Snt)`.
2. Type-identity code (`is_same_v`, `iterator_traits` specializations, overload sets keyed on the
   iterator type) behaves differently from gcc/clang.

## Minimal repro (`repro_min.cpp`)
```cpp
#include <iterator>
#include <vector>
#include <type_traits>
#include <cstdio>
struct Snt {
  int* end = nullptr;
  friend bool operator==(int* p, Snt s){ return p == s.end; }
  friend bool operator==(Snt s, int* p){ return p == s.end; }
};
int main(){
  using VI = std::vector<int>::iterator;
  std::printf("vi_is_intptr=%d snt_vi=%d\n",
    (int)std::is_same_v<VI, int*>, (int)std::sentinel_for<Snt, VI>);
  return 0;
}
```

## Actual vs expected

| compiler | compile | output |
|---|---|---|
| gcc 16.2.0 | rc=0 | `vi_is_intptr=0 snt_vi=0` |
| clang 23.1.7 (GCC16 libstdc++ headers, -latomic) | rc=0 | `vi_is_intptr=0 snt_vi=0` |
| **ftlc 0.5.5** | rc=0 | `vi_is_intptr=1 snt_vi=1` |

`case.cpp` in the same directory shows the same divergence in the concept table:
`-- case : gcc_cc=0 clang_cc=0 ftlc_cc=0`, gcc/clang md5 03e43e2def33e037ae41237517319b3e,
ftlc md5 8b230675fe517ec31cc24a5733820c2a; the last field `viter_snt=0` vs `viter_snt=1`.
`probe_neg_veciter_is_ptr.cpp` prints `vi_is_intptr`, `si_is_charptr`,
`traits_same_as_ptr`, `snt_vi`, `ptr_vi`, `snt_pi`:
gcc/clang `0 0 0 0 0 1`, ftlc `1 1 1 1 1 1`.

## Standard reference
- ISO C++20 [iterator.concept.sentinel] — `sentinel_for<S, I>` = `semiregular<S> && input_or_output_iterator<I>
  && weakly-equality-comparable-with<S, I>`. `std::vector<int>::iterator` in a conforming library is not
  itself `int*`; [container.requirements.general] / [iterator.requirements] require the container's
  `iterator` type to satisfy the iterator concepts, and
  `__normal_iterator` in libstdc++ is the observable implementation.
- cppreference local: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/sentinel_for.html`.
- Note: the standard does not literally forbid an implementation whose contiguous_iterator *is* a
  pointer — but then `operator==(iterator, Snt)` for a class `Snt` that only compares with `int*`
  still would have to resolve; the divergence is that ftlc's concept answers true where the
  gcc/clang library's class type answers false. The observable mismatch is what the issue is about.

## Dedup
See `dedup-search.txt`: 9 GitHub queries + local 1274-issue snapshot — 0 hits on this topic;
`docs/differences.md` has no note (only `rbegin()` at line 87).
