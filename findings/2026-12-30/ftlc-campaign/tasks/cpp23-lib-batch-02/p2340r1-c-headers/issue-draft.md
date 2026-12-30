# issue-draft · P2340R1 — ftlc accepts a C macro name qualified with std:: (std::UINT64_MAX)

**Title**: ftlc accepts `std::UINT64_MAX` / `std::INT32_MAX` (std:: qualified C macro) — ill-formed: macros are not names
**Version**: ftlc 0.5.5 (x64-linux), source revision 04df8fc49ed8
**Severity**: accepts-ill-formed (false negative in diagnostics)

## Minimal repro
```cpp
#include <cstdint>
int main(){ return (int)std::UINT64_MAX > 0; }
```
(full repro in `neg_std_macro_qualified.cpp`; `std::INT32_MAX` in the same file pattern)

## Observed
| compiler | compile rc | run rc | note |
|---|---|---|---|
| gcc 16.2.0 | 1 | - | error: expected unqualified-id before '(' token (after preprocessing `std::` + `18446744073709551615ULL`) |
| clang 23.1.7 | 1 | - | error: expected unqualified-id |
| ftlc 0.5.5 | 0 | 0 | compiles and runs; prints 1 |

## Expected
`UINT64_MAX` is an object-like macro from [cpp.replace] (defined in <cstdint> since the C header is included); macros are not
identities, so `std::UINT64_MAX` after preprocessing is `std::18446744073709551615ULL`, a parse error. P2340R1 only places
*library names* in std:: (and C-header names in the global namespace); it does not make macros "names".
ftlc's predef table has `UINT64_MAX` (`src/front/preprocess.cpp:826`) and its qualified-name handling apparently accepts the
post-expansion token sequence in `std::` position; a macro name is an identifier at lookup time, but after substitution the
result must be rejected.

## Impact
Any program that writes `std::` in front of a C macro (e.g. `std::SIZE_MAX`, `std::UINT64_MAX`, `std::INT32_MAX`)
compiles silently instead of failing.
