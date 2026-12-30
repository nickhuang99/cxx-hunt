# issue draft · opaque enum declaration without a fixed underlying type is accepted

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++11 -O0`

**Summary**: an opaque-enum-declaration of an unscoped enum must carry a fixed underlying type (`enum E : int;`, `[dcl.enum]`). Bare `enum E;` is ill-formed in C++11. GCC 16.2 and Clang 23.1.7 reject; ftlc accepts.

```cpp
// repro_opaque_enum.cpp
enum E;
int main(){ return 0; }
```

**Expected**: gcc `error: use of enum 'E' without previous declaration`; clang `error: ISO C++ forbids forward references to 'enum' types`.

**Got**: ftlc compile rc=0.

Counter-check (all three accept, same out): `enum class Later : short;` + definition, `enum Legacy : long long` (case.cpp).

**Repro files**: `repro_opaque_enum.cpp` (minimal), probe `ext_opaque_no_base.cpp`.

**Dedup**: see dedup-search.txt — no duplicate found.
