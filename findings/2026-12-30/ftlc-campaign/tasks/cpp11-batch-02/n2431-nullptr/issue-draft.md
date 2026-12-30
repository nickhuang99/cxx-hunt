# issue draft · nullptr + 1 accepted, result stays std::nullptr_t

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++11 -O0`

**Summary**: `std::nullptr_t` has no built-in arithmetic operators; `nullptr + 1` is ill-formed. GCC 16.2 and Clang 23.1.7 reject it; ftlc accepts it, and (see `ext_nullptr_type.cpp`) types the result as `std::nullptr_t` with value 1.

```cpp
// repro_nullptr_arith.cpp
int main(){ auto p = nullptr + 1; (void)p; return 0; }
```

**Expected**: gcc `error: invalid operands of types 'std::nullptr_t' and 'int' to binary 'operator+'`; clang `error: invalid operands to binary expression ('std::nullptr_t' and 'int')`.

**Got**: ftlc compile rc=0, run rc=0.
Probe `ext_nullptr_type.cpp`: under ftlc `std::is_same<decltype(nullptr+1), std::nullptr_t>::value` prints 1 and `(long)(nullptr+1)` prints 1; gcc/clang reject the file.

**Repro files**: `repro_nullptr_arith.cpp` (minimal), probes `ext_nullptr_arith.cpp`, `ext_nullptr_type.cpp`.

**Dedup**: see dedup-search.txt — no duplicate found.
