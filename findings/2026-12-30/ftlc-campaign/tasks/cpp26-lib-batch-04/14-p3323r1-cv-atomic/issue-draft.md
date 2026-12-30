# Issue draft (candidate bug — HP 须复现后才提)

**Title**: `C++26 P3323R1: atomic_ref<const T>::value_type is const T (not remove_cv_t<T>), and std::atomic<const int> is accepted`

**Version**: ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8)
**Command**: `FTLC_NOCACHE=1 ftlc -std=c++26 -O0 case.cpp -o out && ./out` (and the min repro)
**Standard**: P3323R1 [atomics.ref.generic.general]: using value_type = remove_cv_t<T>; [atomics.types.generic.general] ill-formed unless is_same_v<T, remove_cv_t<T>>. ftlc threads.hpp atomic_ref has value_type = T and atomic<T> lacks the cv static_assert (atomic<int> non-trivial accept: known #1244 is different, non-trivially-copyable).

## min/atomic_const.cpp (minimal repro)
```cpp
#include <atomic>
int main() { std::atomic<const int> a; (void)a; }
```
**Expected**: gcc 16.2.0: case.cpp cc=0 runs `7 1`; min cc=1 static assertion failed: template argument for std::atomic must not be const or volatile; clang23+gcc16 libstdc++ headers (control) identical
**Got**: ftlc -std=c++26: case.cpp cc=1 static assertion failed (value_type == const int); min atomic_const.cpp cc=0 (accepted, runs rc=0)

Not a duplicate (dedup-search.txt): GitHub API search results recorded there.
