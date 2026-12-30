# issue draft · ftlc still accepts array-vs-array comparison in -std=c++26 (P2865R6 removal not enforced)

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++26 -O0`

**Minimal reproducer** (`min_array_eq.cpp`):
```cpp
int a[2] = {1, 2}, b[2] = {1, 2};
int main() { return a == b; }
```
(same for `a != b`, `a < b`: `neg_array_ne.cpp`, `neg_array_lt.cpp`)

**Expected (gcc 16.2.0 / clang 23.1.7, -std=c++26 -O0)**:
- gcc cc=1 `error: comparison between two arrays is not allowed in C++26 [-Warray-compare]`
- clang cc=1 `error: comparison between two arrays is ill-formed in C++26; to compare array addresses, use unary '+' to decay operands to pointers [-Warray-compare-cxx26]`

**Got (ftlc 0.5.5)**: cc=0, the program builds and runs rc=0 (`a == b` compares the decayed pointers → 0 since two distinct arrays).

**Standard / cppreference citation**:
- cppreference `language/operator_comparison.html`: "array-to-pointer conversions (until C++26) ... The comparison is deprecated if both lhs and rhs have array type prior to the application of these conversions. (since C++20) (until C++26)" — i.e. removed in C++26; P2865R6.
- ISO draft `expr.eq.html` (C++26 removed the built-in array-array equality/relational operators).

**Valid forms still work on all three** (`case.cpp`): array-vs-pointer `a == p` and explicit decay `+a == +b` → out `1 0`, md5 fa1c53cfad89089136b377113339ff82.

**Dedup search** (`dedup-search.txt`, 2026-12-30): "array comparison c++26" total=11 (all unrelated: vectorization/optional/reflection); "array == comparison" total=29 (all unrelated); "array compare operator" total=0. Not a duplicate.
