# issue draft · Non-encodable universal character (surrogate \uD800) in ordinary string literal accepted

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic

**Summary**: `char s[] = "\uD800";` — a surrogate code point is not a valid universal-character-name nor
encodable in an ordinary string literal ([lex.string] / [lex.charset]). GCC 16.2.0 and Clang 23.1.7 reject it;
ftlc 0.5.5 accepts it with rc=0.

```cpp
char s[] = "\uD800";
int main() { return 0; }
```

**Expected**:
- gcc 16.2.0: `error: \uD800 is not a valid universal character`
- clang 23.1.7: `error: invalid universal character`

**Got** (ftlc 0.5.5, `-std=c++26 -O0`): compile rc=0, no diagnostic.

**Related**: #1246 (open) reports the char16_t character-literal variant (`u'\U0001F600'` accepted) —
same family of missing UCN encodability checks.

**Dedup** (2026-12-30): `surrogate+string` 1 hit (#771, closed, debug formatting, unrelated);
`surrogate+universal` 0; earlier broad query `surrogate` -> #1246 (related, not duplicate).

**Repro files**: `min.cpp`, `neg_surrogate.cpp` (same dir).
