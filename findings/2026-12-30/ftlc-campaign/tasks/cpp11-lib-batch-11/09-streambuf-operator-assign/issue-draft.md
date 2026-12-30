# issue-draft — protected member access of standard library classes (std::basic_streambuf / std::basic_ostream) is accepted; no diagnostic

## status
NEW candidate. Dedup (dedup-search.txt): no duplicate. Related but different: #1277 (structured binding to private data members, P0969R0), #1236/#1289/#1309 (aggregate/designated init, not access).

## Version
ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8; flags `-std=c++11 -O0`

## Minimal repro (09-streambuf-operator-assign/repro_min.cpp)
```cpp
#include <sstream>
int main() {
    std::ostringstream s;
    s.rdbuf()->setg(0, 0, 0);   // setg is a PROTECTED member of std::basic_streambuf
    return 0;
}
```
and repro_min2.cpp (`static_cast<std::streambuf&>(a) = b;` — protected operator=),
10's repro_min.cpp (`void f(B& b, std::streambuf& o){ b.swap(o); }` — protected swap),
19's repro_min.cpp (`std::cout = std::move(s);` — protected basic_ostream::operator=(&&)),
20's repro_min.cpp (`std::cout.swap(s);` — protected basic_ostream::swap).

| compiler | -std=c++11 cc | diagnostic |
|---|---|---|
| gcc 16.2.0 | 1 | `'void std::basic_streambuf<char>::setg(...)' is protected within this context` (respectively `'operator=' is protected`, `'swap' is protected`) |
| clang 23.1.7 (gcc16 headers) | 1 | `'setg' is a protected member of 'std::basic_streambuf<char>'` (similarly `'operator='`, `'swap'`) |
| **ftlc 0.5.5** | **0** | none; every repro builds (rc=0) and runs (rc=0) |

Control (probe_user_class.cpp, 09): `struct A { protected: void f() {} }; int main(){ A a; a.f(); return 0; }`
→ gcc cc=1, clang cc=1, **ftlc cc=1** (`'f' is a protected member of 'A'`). So the gap is specific to
members of the EMBEDDED LIBRARY classes (runtime prelude), not user-defined classes.

## Standard basis
- ISO C++11 [streambuf.protected] (27.6.3.4): `basic_streambuf::setg/setp/swap/...` are `protected`; [streambuf.cons]: copy assignment `basic_streambuf& operator=(const basic_streambuf&)` is `protected`.
- ISO C++11 [ostream.members] / [ostream.cons] (27.7.3.3, 27.7.3.5): `basic_ostream::swap(basic_ostream&)` and `operator=(basic_ostream&&)` are `protected`.
- cppreference: `io/basic_streambuf/swap.html`, `io/basic_streambuf/operator=.html`, `io/basic_ostream/swap.html`, `io/basic_ostream/operator=.html` — all mark them `protected`.
- Consequence is not only a missing diagnostic: a user program calling these protected members compiles and runs under ftlc, mutating internal streambuf state (e.g. `setg(0,0,0)` leaves a null get area).

## Root-cause pointer (source HEAD 04df8fc49ed8)
- `src/front/sema_classes.cpp:2294` `sd->user_class = cxx() && !in_runtime();` — classes from the embedded prelude get `user_class=false`.
- `src/front/sema_classes.cpp:1632` `Parser::check_func_access`: `if (!f || !f->cls || !f->cls->is_struct() || !f->cls->sd->user_class) return;`
  and line ~1600 in `check_member_access`: `if (!m->user_class) return;`
  → access checks are skipped for library classes.

## Affected features in this batch
09 (basic_streambuf::operator= / setg), 10 (basic_streambuf::swap), 19 (basic_ostream::operator=), 20 (basic_ostream::swap) — one root cause, one issue.

## Affected CLI
`ftlc -std=c++11 -O0 repro_min.cpp -o out`
