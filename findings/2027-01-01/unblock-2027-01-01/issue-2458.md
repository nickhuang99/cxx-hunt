**Version**: ftlc 0.5.11 (x64-linux official), also 0.5.9 / 0.5.10
**Flags**: `-std=c++23 -O0`

### Summary
`std::ranges::contiguous_range<std::vector<bool>>` is `true` in ftlc. In C++23 `std::vector<bool>` is not contiguous: `vector<bool>::iterator` is not a `contiguous_iterator` ([vector.bool]), so `contiguous_range<vector<bool>>` must be `false` (libstdc++ and libc++ both give false; gcc 16.2.0 / clang 22.1.8 print 0, ftlc prints 1).

### Minimal repro
```cpp
#include <ranges>
#include <vector>
#include <cstdio>
int main(){
    std::printf("contiguous_range<vector<bool>> = %d\n", (int)std::ranges::contiguous_range<std::vector<bool>>);
    std::printf("contiguous_range<vector<char>> = %d\n", (int)std::ranges::contiguous_range<std::vector<char>>);
}
```
- gcc 16.2.0: `0` / `1` (rc=0)
- clang 22.1.8 (libstdc++ 16 headers): `0` / `1` (rc=0)
- ftlc 0.5.11: `1` / `1` (rc=0)

Also `static_assert(!std::ranges::contiguous_range<std::vector<bool>>);` fails in ftlc but passes in gcc/clang.

### Standard reference
- [vector.bool] — `vector<bool>` is a partial specialization with a proxy reference; `vector<bool>::iterator` is a random access iterator that is **not** a `contiguous_iterator` (no `iterator_concept = contiguous_iterator_tag`, `to_address` is not defined for it).
- [range.prim.contig] — `contiguous_range<R>` is `random_access_range<R> && contiguous_iterator<iterator_t<R>> && sized_range<R>`.

### Consequence
Code that dispatches on `std::ranges::contiguous_range<R>` (`.data()`, pointer arithmetic, `std::span` construction, memcpy fast paths) selects the contiguous branch for `std::vector<bool>`.

### Dedup
GitHub search `repo:rysana-os/ftlc` for "contiguous_range" → 2 (both about span/string_view range constructors, #914 / #1084, unrelated); "vector<bool> contiguous" → 1 (#274, vector<bool>::reference is bool&, different); "contiguous iterator" → 0. No duplicate.

### Compiler Explorer
https://godbolt.org/z/bPc47d4nh
