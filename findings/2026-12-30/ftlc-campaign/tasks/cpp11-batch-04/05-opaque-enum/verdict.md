# 05-opaque-enum — DIFF

**Feature**: Forward (opaque) enum declarations — N2764 — ISO C++11 [dcl.enum]/3, /6
**Why introduced**: allow forward-declaring an enumeration (`enum class E : short;` / `enum E : int;`) so an enum can be named before its enumerators are listed, provided the underlying type (enum-base) is fixed; a scoped enum defaults to `int`, an unscoped opaque declaration must carry `: type`.
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/enum.html` ("Opaque enum declaration (C++11)"; unscoped syntax form (3) is `enum name : type ;`, scoped forms (3)/(4) include bare `enum class name ;`). `/mnt/sda3/diabloforum/cxx-2026-12-02/` (N2764).

## 穿透性用例
- `case.cpp`: `enum class Color : unsigned char;` opaque decl then full definition; `enum Plain : short;` unscoped opaque then definition with `-1/300`; `enum class Scoped;` (implicit `int` underlying); opaque-declared enum used as a struct member (`Palette{Color::Green, P_B}`) and as a function parameter before/after enumerator definition; `sizeof` of the enum types (`1 2 4 1`); scoped enumerator qualification `Scoped::S1`; redeclaration `enum class Small : char;` then definition.
- `neg_conflicting_underlying.cpp`: `enum class C : int; enum class C : long;` — all three reject (`redeclared with a different underlying type`).
- `min_opaque_unscoped_no_base.cpp`: (DIFF repro) `enum E;` — an unscoped opaque-enum-declaration without enum-base is ill-formed in C++11 ([dcl.enum]/3: an opaque-enum-declaration that is not scoped shall include a type-specifier-seq after `:`).

## 三方结果 (-std=c++11 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `a20b478e9e34bd9f49d55d6d23faf887` |
| neg_conflicting_underlying.cpp | 1 | 1 | 1 | all reject (different underlying type) |
| min_opaque_unscoped_no_base.cpp | **1** | **1** | **0** (run rc=0) | **DIFF** |

Stdout (all three, case.cpp): `color 2 plain -1 300 scoped 0 1 sizeof 1 2 4 1 pick 255 small 97`.

### DIFF detail
- Repro: `min_opaque_unscoped_no_base.cpp` = `enum E;` + `int main() { return 0; }`
- gcc 16.2.0: `error: use of enum 'E' without previous declaration` (cc=1)
- clang 23.1.7: `error: ISO C++ forbids forward references to 'enum' types` (cc=1)
- ftlc 0.5.5: cc=0, no diagnostic; generated binary runs and returns 0 (the incomplete enum is silently created as an `int`-backed enum; `sizeof(E)` also returns 4 in a probe, and `enum E;` followed by `enum E { A = 1 };` also compiles without complaint).
- Note: this is **not** a C++11-only regression — `-std=c++14/17/20/23` also produce ftlc cc=0 vs gcc=1 clang=1; the rule lives in [dcl.enum]/3 for all standards.
- ftlc source pointer (observation): `src/front/parse_decls.cpp` `Parser::enum_spec()` — `fixed` is set only when `:` is present (`bool fixed = false;` then set on `:`); the C++ branch (`if (name && cxx())`) never rejects an unscoped opaque declaration that has no enum-base when the next token is `;`, so `enum E;` reaches `new_enum(...)` with `underlying = int`.
- Dedup: see `dedup-search.txt` — `opaque enum` 0 hits; `enum forward declaration` 2 hits (#103, #77, unrelated); `enum without underlying type` 3 hits (#199 __int128 enum base, #646 std::to_underlying, #873 static enum data member — all unrelated). Draft in `issue-draft.md`.

**Verdict: DIFF** — all positive opaque-enum behaviour matches byte-for-byte and the conflicting-underlying negative is rejected by all three, but ftlc accepts an ill-formed unscoped opaque enum declaration with no underlying type where gcc=clang reject.
