# 02-ignore-unknown-attributes — 支持

**Feature**: Ignore unknown attributes — P0283R2 — ISO C++17 [dcl.attr.grammar]
**Why introduced**: "All attributes unknown to an implementation are ignored without causing an error" (since C++17) — vendor-specific hints must not break other compilers / build with -Werror.
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/attributes.html` (line: "All attributes unknown to an implementation are ignored without causing an error. (since C++17)"; "Standard attributes cannot be syntactically ignored"). No `__cpp_` macro for this feature in cppreference 17.html.

## 穿透性用例 (case.cpp)
Unknown attributes in many positions: namespace, class, member, enumerator, enum, parameter, statement (if/switch/for), lambda? (kept to declarations), multiple attributes in one sequence (`[[unknown_a, unknown_b]]`), scoped `vendor::attr`, and attributes with argument lists (`vendor::attr_with_args(1, "two", {3,4}, (5+6))`). Also standard attributes still work: `[[fallthrough]]` in a switch (result 3), `[[maybe_unused]]` param, `[[deprecated]]`.
Boundary `neg_standard_attr_wrong_target.cpp`: standard `[[noreturn]]` on a variable.

## 三方结果 (-std=c++17 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `aa95442c73b1c89bb70262c3be68879d` |
| neg_standard_attr_wrong_target.cpp | 0/0 | 1/NA | 0/0 | not gcc=clang (see note) |

Stdout (all three): `switch 4 / loop 0 / ns 1 S 5 E 1 g 7 multi 2 / func 42 / fallthrough 3`.
**Boundary note** (not a DIFF because gcc and clang disagree): `int [[noreturn]] not_a_function = 0;` — clang 23: error `'noreturn' attribute cannot be applied to types` (cc=1); gcc 16: warning `attribute ignored [-Wattributes]` (cc=0); ftlc: accepts silently (cc=0). Same shape for `[[noreturn]]` on a local variable / parameter: clang errors, gcc warns, ftlc accepts. cppreference says standard attributes cannot be syntactically ignored (wrong target is an error), so this is a gcc-vs-clang divergence rather than a clean ftlc DIFF. Also verified with `-Wall`: all three emit `'Old' is deprecated` warning for a used `[[deprecated]]` struct.

**Verdict: 支持** — unknown attributes ignored identically across all three; standard attributes unaffected.
