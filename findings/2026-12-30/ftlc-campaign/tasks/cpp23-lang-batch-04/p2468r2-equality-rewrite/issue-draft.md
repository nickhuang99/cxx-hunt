# Issue draft (candidate bug — HP 须复现后才提)

**Title**: `C++23: rewritten operator!= with a converting operator is accepted without ambiguity (P2468R2)`

**Version**: ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8)
**Command**: `FTLC_NOCACHE=1 ftlc -std=c++23 -O0 repro_equality_ambiguous.cpp -o out`
**Standard**: ISO C++23 [over.match.oper] / [over.match.best] (P2468R2, DR against C++20); P2468R2 §1.2.1 says this example "should be reject[ed]". cppreference `language/overload_resolution.html` DR P2468R2.
**Dedup**: GitHub search `repo:rysana-os/ftlc operator!= ambiguous` → #747 open (reversed operator== candidates kept despite matching nonmember operator!= — opposite direction), #1072, #1194, #316, #44, #1090, #1178, #481, #1201 (none matches); `repo:rysana-os/ftlc "nullptr" "operator=="` → 27 results checked, none matches this repro.

## repro_equality_ambiguous.cpp
```cpp
struct Iterator {
    Iterator() = default;
    Iterator(int*) {}
    bool operator==(const Iterator&) const { return true; }
    operator int*() const { return nullptr; }
};
bool b = nullptr != Iterator{};
```
**Expected** (gcc 16.2.0): `error: ambiguous overload for 'operator!=' (operand types are 'std::nullptr_t' and 'Iterator')`
**Expected** (clang 23.1.7): `error: use of overloaded operator '!=' is ambiguous (with operand types 'std::nullptr_t' and 'Iterator')`
**Got** (ftlc 0.5.5): compiles, rc=0 (runs; `b` is false).

**Note**: the P2468R2 core cases (non-const operator==/!= pair, base class, GenericIterator) all pass in ftlc — DIFF only on the §1.2.1 negative example.
