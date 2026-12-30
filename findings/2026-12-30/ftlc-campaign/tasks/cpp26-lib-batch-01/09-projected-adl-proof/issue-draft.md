# issue-draft · 09-projected-adl-proof — ftlc 0.5.5: std::projected accepts a non-invocable Proj (missing P2538R1 constraints)

**Version**: ftlc 0.5.5 (x64-linux), source revision 04df8fc49ed8
**Severity**: accepts-ill-formed
**Status**: DRAFT for HP review (HP reproduces before filing)

## Minimal repro (`min_projected_constraint.cpp`)
```cpp
#include <ranges>
#include <cstdio>
int main(){
  std::projected<int*, int> p{};
  (void)p;
  std::printf("accepted\n");
}
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++26 -O0 min_projected_constraint.cpp -o out` (gcc: `g++ -std=c++26 -O0`; clang: `clang-23 -std=c++26 -O0 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`)

## Observed
- **gcc 16.2.0**: gcc 16.2.0 cc=1: "template constraint failure for 'template<class _Iter, class _Proj> requires (indirectly_readable<_Iter>) && (indirectly_regular_unary_invocable<...>)" ; clang 23.1.7 cc=1: "constraints not satisfied for class template 'projected'".
- **ftlc 0.5.5**: ftlc 0.5.5 cc=0 run=0, prints "accepted" for std::projected<int*, int>.

## Expected (标准依据)
ISO C++26 [projected]: `template<indirectly_readable I, indirectly_regular_unary_invocable<I> Proj> using projected = projected-impl<I, Proj>::type;` — Proj = int does not model indirectly_regular_unary_invocable<int*>.

## Dedup
See `dedup-search.txt` in this folder.
