# Issue draft (candidate bug — HP 须复现后才提)

**Title**: `C++23: float_denorm_style / float_round_style and their enumerators leak into the global namespace (must be std:: only, [depr.numeric.limits.has.denorm])`

**Version**: ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8)
**Command**: `FTLC_NOCACHE=1 ftlc -std=c++23 -O0 repro_min.cpp -o out` (and diff_global_float_denorm_style.cpp with `#include <limits>`)
**Standard**: ISO C++23 [depr.numeric.limits.has.denorm] D.11: `namespace std { enum float_denorm_style { denorm_indeterminate = -1, denorm_absent = 0, denorm_present = 1 }; }` — the enumeration and its enumerators are declared in namespace std. P2614R2 deprecates the member; the name is still `std::float_denorm_style`.
**Dedup**: GitHub search `repo:rysana-os/ftlc float_denorm_style` → 0; `global namespace` → #91 (`The standard library lives in the global namespace`, open) — that issue is the general "ftlc std library is in the global namespace" family and does NOT mention float_denorm_style; `numeric_limits` → let us note only the observed hits. This report is a concrete instance of the prelude leaking a std-only name into :: ; reference #91 if triaged as duplicate-of-family.

## repro_min.cpp (minimal, no headers needed)
```cpp
int main(){ return (int)float_denorm_style::denorm_present; }
```
**Expected** (gcc 16.2.0): `error: 'float_denorm_style' was not declared in this scope; did you mean 'std::float_denorm_style'?`
**Expected** (clang 23.1.7): `error: use of undeclared identifier 'float_denorm_style'; did you mean 'std::float_denorm_style'?`
**Got** (ftlc 0.5.5): cc=0; runs; returns 1 (denorm_present == 1).

With `#include <limits>` (diff_global_float_denorm_style.cpp):
```cpp
#include <limits>
#include <cstdio>
int main(){ std::printf("%d\n", (int)float_denorm_style::denorm_present); }
```
gcc/clang cc=1 (`'float_denorm_style' has not been declared`); ftlc cc=0, prints `1`.

Also / ::float_denorm_style both accepted (probe: `int main(){ ::float_denorm_style s = 0; return (int)s; }` cc=0 for ftlc, rejected by gcc/clang), `std::is_same_v<float_denorm_style, std::float_denorm_style>` is true under ftlc (1) and is an error under gcc, and enumerators `denorm_present` / `round_to_nearest` are also visible unqualified in the global namespace under ftlc.

**Cause** (source 04df8fc): `src/rt/prelude/utility.hpp:18-20` — `enum float_round_style {...}; enum float_denorm_style {...};` are written at the prelude top level (the prelude is joined text; the library image exposes std names in std and also these unqualified names leak because the enum is not enclosed in the std namespace mapping). Contrast `vector<int>` unqualified IS correctly rejected by ftlc (`use of undeclared identifier 'vector'`), so this is specific to the prelude's unqualified enum declarations, not a general namespace rule.
**Note**: P2614R2 only deprecates — the member `std::numeric_limits<double>::has_denorm` works in all three (case.cpp `1 1`, md5 4439a7a296ee24e78e402d0cd534fa27); this report is the namespace leak, not the deprecation.
