**Version**: ftlc 0.5.8 / 0.5.9 / 0.5.10 (x64-linux official)
**Flags**: `-std=c++23 -O0`

### Summary
When a namespace re-exports two same-named functions from two different namespaces with two using-declarations (`using a::f; using b::f;`), a later `using x3::f;` only brings in the **second** one: calling `f("hi")` is matched against `b::f(wchar_t const*)` alone and fails. [namespace.udecl]/11: the using-declaration introduces the set of declarations found by unqualified lookup, so both overloads must be re-exported. gcc 16.2.0 and clang 22.1.8 accept.

### Minimal repro (2 lines)
```cpp
namespace x3 { namespace a { int f(char const*); } namespace b { int f(wchar_t const*); } using a::f; using b::f; }
void g(){ using x3::f; f("hi"); }
```
- ftlc 0.5.10: rc=1 `error: cannot convert 'const char*' to 'const wchar_t*'` (0.5.8/0.5.9 same)
- gcc 16.2.0: rc=0
- clang 22.1.8: rc=0

### Variants (ftlc / gcc)
| variant | ftlc | gcc |
|---|---|---|
| qualified call `x3::f("hi")` (no second using) | 0 | 0 |
| one namespace with two overloads, `using x3::f;` | 0 | 0 |
| `using x3::a::f; using x3::b::f;` at top level, call `f("hi")` | 0 | 0 |
| re-export through `using x3::f;` | 1 | 0 |

### Real-world hit
Boost.Spirit.X3 `boost/spirit/home/x3/string/literal_string.hpp:192-197` does exactly this:
```cpp
using standard::string; using standard::lit;
using standard_wide::string; using standard_wide::lit;
```
so `using boost::spirit::x3::lit; lit("kimpo")` fails with `no matching function for call to 'boost::spirit::x3::standard_wide::lit(const char[6])'` (libs/spirit/test/x3/lit2.cpp:22, difference.cpp:29).

### Related
#2222 is the using-directive form of a using-declaration losing overloads (`using C::f; f(1,2)`), a different spelling of the same family; this report is the two-using-declaration re-export case.

### Dedup (GitHub search, repo:rysana-os/ftlc is:issue, 2027-01-01)
- `"using a::f; using b::f;"` → #2222 (using-declaration finds overloads through multiple using-directives, p129), others #2362–#2376 (0.5.9 C++23 audits); `"using declaration" overload lost` → #1090 (closed, local operator template); `"re-export" using` → 0. #2222 is a different spelling: here a namespace re-exports `using a::f; using b::f;` and a later `using x3::f;` brings only the second.

### Compiler Explorer
https://godbolt.org/z/cfbvz4KcK
