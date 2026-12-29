# issue draft · P0061R1 `__has_include` invalid forms accepted without error

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic

**Summary**: ftlc accepts malformed uses of `__has_include` in `#if` that GCC 16.2 and Clang 23.1.7 reject, silently evaluating them to 0:

```cpp
#if __has_include(<cstdio>, "x.h")   // gcc/clang: error; ftlc: 0, rc=0
#if __has_include()                  // gcc/clang: error; ftlc: 0, rc=0
#if __has_include                    // gcc/clang: error; ftlc: 0, rc=0
```

**Expected** (gcc 16.2.0 / clang 23.1.7, `-std=c++17 -O0`):
- `__has_include(<cstdio>, "x.h")`: `error: missing ')' after '__has_include' operand` / `missing ')' after '__has_include'`
- `__has_include()`: `error: operator '__has_include' requires a header-name` / `expected "FILENAME" or <FILENAME>`
- bare `__has_include`: `error: missing '(' before '__has_include' operand` / `missing '(' after '__has_include'`

**Got** (ftlc 0.5.5, `-std=c++17 -O0`): compile rc=0 in all three; each expression evaluates to 0.

**Source hint**: `src/front/preprocess.cpp` ~2883: the `has_query && LParen` branch scans to the matching `)` with a depth counter and appends extra tokens to `arg` without validating; when `(` is missing, the identifier falls through to the ordinary-macro path and evaluates to 0.

**Repro files**: `repro_two_args.cpp`, `repro_no_args.cpp`, `repro_bare.cpp` (same dir). Commands in `cmd.txt` / `result.txt`.

**Dedup search** (GitHub API, repo:rysana-os/ftlc, 2026-12-30):
- `__has_include` → 3 hits: #228 (NEON header), #956 (packet headers), #697 (version macro) — incidental mentions only, none about malformed operands.
- `"malformed __has_include"` → 0 hits.
- `"__has_include operand"` → 0 hits.
- Context: #686 relates to lexing disabled `#if` branches (different defect). No duplicate found. (A 4th query hit the anonymous API rate limit; noted honestly.)
