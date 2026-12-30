# issue draft · static_assert accepts a plain pointer as its message (P2741R3)

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic

**Summary**: P2741R3 (C++26) requires the static_assert message to be a string literal or a constant
expression of a class type with `data()` and `size()`. `constexpr const char* m = "msg"; static_assert(1==1, m);`
is rejected by GCC 16.2.0 and Clang 23.1.7 but accepted by ftlc 0.5.5.

```cpp
constexpr const char* m = "msg";
static_assert(1 == 1, m);
int main() { return 0; }
```

**Expected**:
- gcc: `error: request for member 'size' in 'm', which is of non-class type 'const char* const'`
- clang: `error: the message in a static assertion must be a string literal or an object with 'data()' and 'size()' member functions`

**Got** (ftlc 0.5.5, `-std=c++26 -O0`): compile rc=0, no diagnostic.

**Related**: #361 (closed) — "C++26: the text of a `static_assert` message object (P2741) is not shown" — different
symptom (the object message *is* shown correctly here: `static assertion failed: oops` in all three).

**Dedup** (2026-12-30): `static_assert+message+P2741` 1 hit (#361, related not duplicate);
`static_assert+message` 3 hits (#488/#361/#1120, unrelated except #361).

**Repro files**: `min.cpp`, `neg_pointer_message.cpp`, `probe_failing_msg.cpp` (same dir).
