# Issue draft (candidate bug — HP 须复现后才提)

**Title**: `C++20: defaulted member comparison with a by-value parameter is accepted (parameter type must be const C& / C uniformly)`

**Version**: ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8)
**Command**: `FTLC_NOCACHE=1 ftlc -std=c++20 -O0 repro_min.cpp -o out`

**Standard**: ISO C++20 [class.compare.default]/1.3 — a defaulted comparison operator function shall "either have two parameters of type const C& or two parameters of type C, where the implicit object parameter (if any) is considered to be the first parameter". For a member `bool S::operator==(S) const = default;`, the implicit object parameter is `const S&` while the explicit parameter is `S`, mixing the two forms → ill-formed. P1946R0 allows by-value defaulted comparisons: `friend bool operator==(S, S) = default;` (both parameters `S`). ISO draft local: /mnt/sda3/diabloforum/cxx-2026-12-02/class.compare.default.html §1.3. cppreference local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/default_comparisons.html.

**Dedup**: see `dedup-search.txt` — `"defaulted" "operator==" by value` 1 unrelated (#1185); `defaulted comparison by value` 0; snapshot grep 0 for this parameter-type rule (#317/#481 are about overload lookup, not parameter types). No duplicate.

## repro_min.cpp
```cpp
struct S { int v; bool operator==(S) const = default; };
int main(){ S a{1}; return a == a; }
```

**Expected (gcc 16.2.0)**: `error: defaulted member 'bool S::operator==(S) const' must have parameter type 'const S&'`
**Expected (clang 23.1.7)**: `error: invalid parameter type for defaulted equality comparison operator; found 'S', expected 'const S &'`
**Got (ftlc 0.5.5)**: compiles rc=0, runs rc=0.

## Wider probes
- `bool operator==(S) = default;` (non-const member) → gcc/clang reject, ftlc accepts too.
- `friend bool operator==(const S, const S) = default;` → clang rejects, gcc + ftlc accept (gcc≠clang, not counted).
- Control: `bool operator==(const S&) const = default;` and `friend bool operator==(S, S) = default;` → all three accept; positive case.cpp md5 fa1c53cfad89089136b377113339ff82.
