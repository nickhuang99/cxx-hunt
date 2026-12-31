**Version**: ftlc 0.5.8 / 0.5.9 / 0.5.10 (x64-linux official); GCC 16.2.0, Clang 22.1.8
**Flags**: `-std=c++23 -O0`

### Summary
A **using-declaration** naming a member alias of `std::bind`'s return type — `decltype(b)::result_type` — is a parse error: `expected ';' but found '::'`. The member alias exists when spelled through a named typedef (`BT::result_type`), but the same access via `decltype(b)::result_type` fails to parse, and `decltype(b)`'s type has no `result_type` at all. `std::bind`'s return type is required to expose `result_type` ([func.bind.bind]/1). gcc 16.2.0 and clang 22.1.8 accept the code.

### Minimal repro (4 lines)
```cpp
#include <functional>
int f() noexcept { return 0; }
auto b = std::bind(f);
using R = decltype(b)::result_type;
```
- ftlc 0.5.10: rc=1 `error: expected ';' but found '::'` (0.5.8/0.5.9 identical)
- gcc 16.2.0: rc=0
- clang 22.1.8: rc=0

### Variants (`-std=c++23 -O0`)
| code | ftlc 0.5.10 | gcc | clang |
|---|---|---|---|
| `using R = decltype(b)::result_type;` | 1 (`expected ';' but found '::'`) | 0 | 0 |
| `using BT = decltype(b); using R = BT::result_type;` | 1 (`no type named 'result_type' in '__ftl_bind_t<__ftl_bind_auto, int (*)() noexcept>'`) | 0 | 0 |
| `using R = typename decltype(b)::result_type;` | 1 (`expected ';' but found '::'`) | 0 | 0 |

Note: `decltype(expr)::name` in general works in ftlc (`struct A{using T=int;}; A a; using R = decltype(a)::T;` compiles) — the failure is specific to `std::bind`'s return type (`__ftl_bind_t`), which (a) rejects the `decltype(b)::` parse and (b) has no `result_type` member at all.

### Background
Also observed with libstdc++'s own bind tests (`20_util/bind/83427.cc`, `79798.cc`) — the second symptom below is from `79798.cc`.

### Second symptom (same TU family, likely same __ftl_bind_t)
```cpp
#include <functional>
struct X {};
const X f(int);
struct Y { void operator()(X&&) = delete; int operator()(const X&&); };
auto b = std::bind(Y(), std::bind(f, std::placeholders::_1));
int main(){ return b(1); }
```
- ftlc 0.5.10: rc=1 `no matching member function for call to 'operator()(int)'`
- gcc 16.2.0: rc=0 · clang 22.1.8: rc=0

### Dedup (GitHub search, repo:rysana-os/ftlc is:issue, 2027-01-01)
- `"result_type" bind` → 0; `"decltype(b)::result_type"` → 0; `"std::bind"` → #1265/#1253/#1252/#1104/#91/#179 — none about `decltype(b)::result_type` or the missing member on the bind return type.

### Compiler Explorer
https://godbolt.org/z/d3cdxoxT1
