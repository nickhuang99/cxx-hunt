# 12-digit-separators — DIFF

**Feature**: Single quote as digit separator — N3781 — ISO C++14 [lex.icon] / [lex.fcon] / [lex.ppnumber]
**Why introduced**: allow a `'` between digits in numeric literals for readability (ignored in value); cppreference `integer_literal.html` "Optional single quotes (') may be inserted between the digits as a separator".
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/integer_literal.html`, `floating_literal.html`; no feature-test macro.

## 穿透性用例 (case.cpp)
`1'000'000`, `1'2'3`, `0xDEAD'BEEF'CAFEULL`, `0b1010'1010u`, octal `07'7'7`, `1'234.5'6`, exponent `1'2e1'0`, hex float `0x1'2p1'0`, string `"1'000 not a separator"`, char `'\''`, `'a'`, `9'223'372'036'854'775'807LL`.
Negatives: `neg_double.cpp` (`1''000`), `neg_trailing.cpp` (`1'000'`), `neg_after_prefix.cpp` (`0x'1F`), `neg_prefix_0b.cpp` (`0b'1010`); probe `probe_leading_octal.cpp` (`0'123` = octal 0123 = 83, all three agree).

## 三方结果 (-std=c++14 -O0)
| file | gcc cc/run | clang cc/run | ftlc cc/run | agree |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `ef57ebb838f3c9f98733906f64557fd6` |
| neg_double.cpp | 1 | 1 | 1 | all reject |
| neg_trailing.cpp | 1 | 1 | 1 | all reject |
| probe_leading_octal.cpp | 0/83 | 0/83 | 0/83 | agree |
| neg_after_prefix.cpp (= min_separator_after_prefix.cpp) | 1 | 1 | 0/31 | **DIFF** |
| neg_prefix_0b.cpp (= min_separator_after_0b.cpp) | 1 | 1 | 0/10 | **DIFF** |

Stdout (all three, case.cpp): `a=1000000 d=123 b=244837814094590 c=170 oct=511 e=1234.56 f=120000000000 g=18432 s=1'000 not a separator ch=39 q=a big=9...`.

## DIFF — separator immediately after a base indicator is accepted
- `min_separator_after_prefix.cpp`: `int main() { return 0x'1F; }` — gcc cc=1 `digit separator after base indicator`; clang cc=1 `invalid suffix 'x'1F' on integer constant`; ftlc cc=0, only `warning: numeric literal '0x'1F' has no digits after its prefix [-Winvalid-number-literal]` (lexer_raw.cpp:1839), rc=31.
- `min_separator_after_0b.cpp`: `int main() { return 0b'1010; }` — gcc/clang cc=1; ftlc cc=0 (warning only, `0b'1010` evaluated), rc=10.
- ISO C++14 [lex.icon]: digit-separator can appear only between digits (`0x` must be followed by a hexadecimal-digit, not `'`); ill-formed, diagnostic required.
- Accepted by ftlc in c++14/17/20/23 (same lexer warning path as the empty `0b` literal in feature 02).
- Dedup (`dedup-search.txt`): "digit separator prefix", "0x' digit", "numeric literal no digits", "no digits after its prefix" → only #1212 (hex floating literal without exponent), #724 (sscanf), #345/#541 unrelated. No duplicate of the digit-separator policy. Draft: `issue-draft.md`.

**Verdict: DIFF** — positive digit-separator semantics agree, but ftlc accepts separators in ill-formed positions (after `0x`/`0b`) that gcc=clang reject.
