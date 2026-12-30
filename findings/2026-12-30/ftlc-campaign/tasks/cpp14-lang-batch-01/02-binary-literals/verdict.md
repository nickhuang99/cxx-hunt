# 02-binary-literals — DIFF

**Feature**: Binary literals (FTM) — N3472 — ISO C++14 [lex.icon] (2.14.2)
**Why introduced**: allow `0b`/`0B` binary integer literals in source (bit masks readable); FTM `__cpp_binary_literals = 201304L`.
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/integer_literal.html` (binary-prefix, `0b`/`0B` + binary-digits); FTM value in all three: `__cpp_binary_literals=201304L`.

## 穿透性用例 (case.cpp)
`0b0`, `0b1010`, `0B10000000`, `0b...u`, `0B...L`, `...ULL`, `uint8_t`, array size `int arr[0b11]`, switch case, loop bound.
Negatives: `neg_invalid_digit.cpp` (`0b102`), `neg_empty.cpp` (`0b` with no digits).

## 三方结果 (-std=c++14 -O0)
| file | gcc cc/run | clang cc/run | ftlc cc/run | agree |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `0e22288a4615fcd0b00a4bec665d55a3` |
| neg_invalid_digit.cpp | 1 | 1 | 1 | all reject |
| neg_empty.cpp (= min_empty_binary_literal.cpp) | 1 | 1 | 0/0 | **DIFF** |

Stdout (all three, case.cpp): `a=0 b=10 u=255 l=1024 ull=4042322160 byte=85 sw=1 sum=6`.

## DIFF — `0b` with no digits is accepted (warning only)
- `min_empty_binary_literal.cpp`: `int main() { return 0b; }`
- gcc 16.2.0: cc=1 `error: unable to find numeric literal operator 'operator""b'`
- clang 23.1.7: cc=1 `error: invalid digit 'b' in octal constant`
- ftlc 0.5.5: cc=0, only `warning: numeric literal '0b' has no digits after its prefix [-Winvalid-number-literal]` (lexer_raw.cpp:1839), rc=0.
- ISO C++14 [lex.icon]: binary-literal requires `0b` followed by one or more binary-digit; a diagnostic is required.
- Dedup: see `dedup-search.txt` — closest open issue #1212 (hex floating literals without binary exponent, ill-formed per [lex.fcon]), a related but different lexical-literal acceptance defect; no duplicate of the empty `0b` literal.
- Draft: `issue-draft.md`.

**Verdict: DIFF** — positive binary-literal semantics agree; ftlc accepts the ill-formed `0b` literal that gcc=clang reject.
