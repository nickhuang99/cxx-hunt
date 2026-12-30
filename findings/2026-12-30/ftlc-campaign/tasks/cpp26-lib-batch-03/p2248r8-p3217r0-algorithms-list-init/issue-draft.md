# Issue draft — P2248R8/P3217R0: ftlc rejects list-initialization of range algorithms (`std::ranges::fill(v, {1, 2})`)

**状态**: 草稿（HP 复核后才提）。**查重**: dedup-search.txt — snapshot 1274 issues, no duplicate.
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8. gcc 16.2.0 / clang 23.1.7 (gcc16 headers) accept.
**类别**: std library / <algorithm> ranges algorithms missing the P2248R8 default template argument `T = ...`.

## Minimal repro (min.cpp)
```cpp
#include <algorithm>
#include <vector>
#include <utility>
int main() {
  std::vector<std::pair<int,int>> v(2);
  std::ranges::fill(v, {1, 2});   // P2248R8: T deduces as pair<int,int>
  return v[0].first + v[1].second;
}
```
Also `std::ranges::count(w, {1})` fails the same way.

## Expected (gcc 16.2.0, clang 23.1.7 with gcc16 headers)
cc=0; runs, returns 3 (`1 2` in case.cpp).

## Got (ftlc 0.5.5)
```
min.cpp:6:3: error: no matching function for call to '__ranges_fill(std::vector<std::pair<int, int>>, <brace-enclosed initializer list>)'
  note: candidate 'template <class R, class T> __ranges_fill(R&&, const T&)': cannot deduce template parameter 'T'
```
So the `T` template parameter of `ranges::fill`/`count` (and the rest of the algorithms P2248R8 covers, P3217R0) has no default argument → braced-init-list cannot deduce T.

## Standard
P2248R8 "Enabling list-initialization for algorithms" + P3217R0; [alg.fill] `template<input_iterator I, sentinel_for<I> S, class T = iter_value_t<I>, ...>`; cppreference compiler_support/26.html libstdc++ 15 row, `__cpp_lib_algorithm_default_value_type` (FTM, missing in ftlc → #701 known, no separate issue).

## Note
`case.cpp` positive path (with an explicit `std::pair{1,2}`) is 3-way identical (md5 3a4a8d893a62f72c792a7930eb754bd5 in the clang16h control; gcc = same); only the braced form fails in ftlc.
