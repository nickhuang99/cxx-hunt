# Issue draft — P2642R6: ftlc has no `std::layout_left_padded` / `std::layout_right_padded` in <mdspan>

**状态**: 草稿（HP 复核后才提）。**查重**: dedup-search.txt — snapshot 1274 issues, no duplicate (#791/#808/#809/#850 are layout_stride/submdspan bugs, different).
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8. gcc 16.2.0 / clang 23.1.7 (gcc16 headers) accept.
**类别**: std library / <mdspan> missing C++26 layouts.

## Minimal repro (min.cpp)
```cpp
#include <mdspan>
#include <cstddef>
int main() {
  using E = std::extents<std::size_t, 3, 4>;
  std::layout_left_padded<16>::mapping<E> m(E{});
  return (int)m.stride(1);
}
```

## Expected (gcc 16.2.0, clang 23.1.7 with gcc16 headers)
cc=0; runs, returns 16 (`1 16 8 1|9 0|51` in case.cpp: stride(0)=1, stride(1)=16; right_padded<8> stride(0)=8, stride(1)=1).

## Got (ftlc 0.5.5)
```
min.cpp:5:3: error: use of undeclared identifier 'layout_left_padded'
```
`src/rt/prelude/mdspan_flat.hpp` declares only `layout_right`, `layout_left`, `layout_stride` (lines 294-296, 327); no padded layout exists. `__cpp_lib_mdspan` is also missing (202207L gcc vs absent ftlc → #701 known).

## Standard
P2642R6 "Padded mdspan layouts" (C++26); [mdspan.layout.padding] `template<size_t PaddingValue> struct layout_left_padded;` / `layout_right_padded`; cppreference mdspan pages `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/mdspan.html`.
