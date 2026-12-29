# issue-draft: lambda trailing-return-type cannot see its own init-capture (P2036R3 / CWG 2116, DR to C++11)

Version: ftlc 0.5.5 (x64-linux), source tree HEAD 04df8fc49ed8
Standard: `-std=c++23 -O0` (same failure under `-std=c++17`)

## Symptom
ftlc rejects a lambda whose trailing return type names an init-capture:

```cpp
int main() { auto f = [n = 1]() -> decltype(n) { return n; }; return f(); }
```

ftlc: `error: use of undeclared identifier 'n'` (rc=1)
gcc 16.2.0 / clang 23.1.7: compile rc=0, program returns 1.

Minimum repro: `min_repro.cpp` in this directory.
Negative control (really undeclared name must still be rejected): `neg_undeclared.cpp` — all three compilers reject (`use of undeclared identifier 'z'` / `'z' was not declared in this scope`).

## Expected (gcc = clang)
`decltype(n)` in the trailing return type resolves to the capture `n` (int), so the lambda returns int 1.
Full `case.cpp`: gcc=clang rc=0, md5 3c44fecdd0dc7b6cca2f9977815d4e6b, output:
```
6
6
3.5
5
```
(decltype(n) == int after capture shadowing the outer `double`/`int`; `self = t` capture usable in trailing return type.)

## Standard reference
- P2036R3 "Change scope of lambda trailing-return-type" (DR11, retroactive to C++11).
- P2579R0 "Scope of lambda trailing-return-type and capture initializers".
- ISO draft [basic.scope.lambda] (local: /mnt/sda3/diabloforum/cxx-2026-12-02/basic.scope.lambda.html):
  "A lambda-expression E introduces a lambda scope that starts immediately after the lambda-introducer of E and extends to the end of the compound-statement of E."
  The lambda-introducer includes the capture components, so init-captures are in scope in the trailing-return-type.
- cppreference language/lambda.html (local mirror /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/lambda.html).

## Dedup (GitHub search, repo:rysana-os/ftlc, 2026-12-30)
- `2036` → 0
- `P2036` → 0
- `lambda+trailing+return+type` → 0
- `init-capture+decltype` → 1 hit: #701 (feature-test macros) — unrelated
- `trailing-return-type` → 7 hits (#640, #1175, #1191, #791, #50, …) — none about init-capture scope in trailing return type
No existing issue.
