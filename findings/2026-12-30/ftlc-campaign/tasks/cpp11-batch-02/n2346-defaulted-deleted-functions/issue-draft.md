# issue draft · repeated `= delete` declaration accepted (missing redefinition diagnostic)

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++11 -O0`

**Summary**: a function may be `= delete`d at most once; repeating the deleted definition is a redefinition (`[dcl.fct.def.delete]`). GCC 16.2 and Clang 23.1.7 reject; ftlc accepts silently.

```cpp
// repro_delete_twice.cpp
void g() = delete;
void g() = delete;
int main(){ return 0; }
```

**Expected**: gcc `error: redefinition of 'void g()'`; clang `error: redefinition of 'g'`.

**Got**: ftlc compile rc=0 (no diagnostic), run rc=0.

**Repro files**: `repro_delete_twice.cpp` (minimal), probe `ext_delete_non_special.cpp`.

**Dedup**: see dedup-search.txt — no duplicate found.
