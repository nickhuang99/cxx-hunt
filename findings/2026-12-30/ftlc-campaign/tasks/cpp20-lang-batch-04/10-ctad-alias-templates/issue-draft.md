# Issue draft (candidate bug — HP 须复现后才提)

**Title**: `C++20: deduction guide declared for an alias template is accepted (should be ill-formed)`

**Version**: ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8)
**Command**: `FTLC_NOCACHE=1 ftlc -std=c++20 -O0 repro_min.cpp -o out`

**Standard**: ISO C++20 [temp.deduct.guide]/1/3 — a deduction-guide's simple-template-id shall name a class template specialization and its simple-template-name shall be the same identifier as the template-name of the simple-template-id. An alias template is not a class template, so a deduction guide for an alias template is ill-formed. ISO draft local: /mnt/sda3/diabloforum/cxx-2026-12-02/temp.deduct.guide.html. cppreference local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/class_template_argument_deduction.html ("Deduction for alias templates" — alias CTAD generates guides from the aliased class template's guides, it does not allow user guides).

**Dedup**: see `dedup-search.txt` — `alias deduction guide` total 0; `"alias" "deduction"` 3 unrelated; `deduction guide` 4 (#243/#810/#1087/#1256) all unrelated; snapshot grep 0. No duplicate.

## repro_min.cpp
```cpp
template<class T> struct V { T a; V(T x):a(x){} };
template<class T> using AV = V<T>;
template<class T> AV(T) -> AV<T>;
int main(){ AV v{1}; return v.a - 1; }
```

**Expected (gcc 16.2.0)**: `error: expected initializer before '->' token`
**Expected (clang 23.1.7)**: `error: cannot specify deduction guide for alias template 'AV'`
**Got (ftlc 0.5.5)**: compiles rc=0, runs rc=0 (the guide is silently accepted/ignored).

## Notes
- Positive side (P1814R0 proper): alias-template CTAD `AliasVec v(42)`, `AliasPtr p(&x)`, partially-specialised `AliasPair ap{1.5, 2}` all match gcc=clang (`case.cpp` md5 661dbd2ec8d3f54210b713dd74d7e660).
- The related `__cpp_deduction_guides` FTM differs: ftlc 201703 vs gcc 201907 (clang 23.1.7 also reports 201703) — clang agrees with ftlc, so not a ftlc-specific FTM issue here.
