# 04-p3034r1-module-decl-macro-dr20 — ftlc-unsupported

**Feature**: DR20: Disallow module declarations to be macros — P3034R1 — ISO [cpp.module] / [basic.def.odr]
**Why introduced**: a module name (or partition) component must not be an identifier macro-expanded from an object-like macro; the `export module M;` with `#define M foo` is ill-formed (retroactive to C++20).
**Local sources**: cppreference `language/modules.html` (DR table `P3034R1 C++20 module names and module partitions could contain identifiers defined as object-like macros → prohibited`); ISO draft.

## 穿透性用例 (case.cpp + case_macro_partition.cpp + neg_no_macro.cpp)
- `#define M foo; export module M;` and `#define P :part; export module X P;` (macro in a partition name).

## 三方结果 (-std=c++26 -O0)
| case | gcc_cc | clang_cc | ftlc_cc | first error |
|---|---|---|---|---|
| case.cpp | 1 | 1 | 1 | gcc: `'module' does not name a type`; clang: `module name component 'M' cannot be a object-like macro`; **ftlc: `FTLC does not support C++ modules other than \`import std;\``** |
| case_macro_partition.cpp | 1 | 1 | 1 | ff/cc/ttltc same module-unsupported |
| neg_no_macro.cpp (`export module OkName;`) | 1 | 1 | 1 | gcc/clang need `-fmodules`/gcm; ftlc module-unsupported |

**Verdict: ftlc-unsupported** — ftlc refuses ALL module declarations with its documented message (`FTLC does not support C++ modules other than \`import std;\``); the macro rule itself is therefore not tested for ftlc. No new issue (documented module limitation, same as cpp23 `11-modules` / `p1502r1-header-units` rows).
