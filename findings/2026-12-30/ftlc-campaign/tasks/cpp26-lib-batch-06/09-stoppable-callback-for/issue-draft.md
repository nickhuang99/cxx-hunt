# Issue draft (candidate bug — HP 须复现后才提)

**Title**: `C++: a lambda with a capture-default ([&]{} / [=]{}) is treated as captureless and converts to a function pointer (is_convertible=1, std::stop_callback<void(*)()> ctor accepted)`

**Version**: ftlc 0.5.5 (x64-linux), source revision 04df8fc49ed8
**Command**: `FTLC_NOCACHE=1 ftlc -std=c++26 -O0 min/repro.cpp -o out && ./out` (also reproduces at -std=c++20 and with -fstrict-std)
**Standard**: [expr.prim.lambda.closure]/7 (a lambda has the conversion function to pointer-to-function ONLY if it has NO lambda-capture; `[&]` / `[=]` is a capture-default, so a zero-capture `[&]{}` is NOT captureless). [stoptoken.concepts]/1 + [stopcallback]/3 constrain the stop_callback ctor on that conversion.

## Minimal repro (`min/repro.cpp`)
```cpp
int main() { int x = 1; void (*fp)() = [&]{}; (void)fp; (void)x; }
```
**Expected** (gcc 16.2.0 / clang 23.1.7):
```
error: cannot convert 'main()::<lambda()>' to 'void (*)()' in initialization
```
**Got** (ftlc 0.5.5): cc=0, run=0, no diagnostic.

## Observable through the C++26 stop_token API (`min/repro_stop_callback.cpp`)
```cpp
#include <stop_token>
#include <cstdio>
int main() { std::stop_source s; std::stop_token t = s.get_token(); int k = 0;
  std::stop_callback<void (*)()> cb(t, [&]{});   // ill-formed: [&]{} has no conversion to void(*)
  s.request_stop(); std::printf("k=%d\n", k); }
```
- gcc/clang: cc=1 (`no matching function for call to std::stop_callback<void (*)()>::stop_callback(...)`)
- ftlc: cc=0, runs, prints `k=0`.

## Type-trait form (`probe_is_convertible.cpp`, three-way)
```
gcc/clang: [&]=0 [=]=0 [&x]=0 []=1
ftlc 0.5.5: [&]=1 [=]=1 [&x]=0 []=1
```

## Cause (source reading, /tmp/rysana-os-ftlc-04df8fc)
`src/front/sema_funcptr.cpp:824`:
```cpp
bool Parser::is_captureless(Type* t) const {
    return t->is_struct() && t->sd->fields.empty() && t->sd->is_closure;
}
```
`is_captureless()` tests only whether the closure has zero data fields; it does not record whether
the lambda-introducer contained a capture-default (`[&]` / `[=]`). A capture-default with no odr-used
entities yields a zero-field closure, which is therefore misclassified as captureless and given the
conversion to function pointer (`closure_to_fn_ptr`).

## Dedup
See `dedup-search.txt`: GitHub issue search + the 1274-issue local snapshot have no match.
Closest related: #1222 (capture-default not first in introducer), #448 [closed] (captureless lambda
calling static member template — opposite direction), #1547 [open] (stop_callback accepts a type that
does not satisfy invocable — different constraint; the callback type here IS invocable).
**New issue candidate.**
