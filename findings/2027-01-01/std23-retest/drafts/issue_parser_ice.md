**Version**: ftlc 0.5.8 / 0.5.9 / 0.5.10 (x64-linux official)
**Flags**: `-std=c++23 -O0`

### Summary
An unqualified call to a function template named `string` that a `using namespace` directive brings in crashes the compiler with an internal compiler error (signal 11, exit 4). gcc 16.2.0 and clang 22.1.8 compile the program cleanly.

### Minimal repro (3 lines)
```cpp
namespace lib { template<class T> int string(T); }
using namespace lib;
int main(){ string("a"); }
```
- ftlc 0.5.10: `ftlc: internal compiler error (signal 11)` (exit 4)
- ftlc 0.5.8 / 0.5.9: same crash
- gcc 16.2.0: rc=0
- clang 22.1.8: rc=0

### Variants (all `-std=c++23 -O0`)
| code | ftlc 0.5.10 |
|---|---|
| `namespace lib { template<class T> int string(T); } using namespace lib; string("a");` | ICE (4) |
| same with `string(1)` (int argument) | ICE (4) |
| same with `auto p = string("a");` at namespace scope | ICE (4) |
| same with `using T = decltype(string("a"));` | ICE (4) |
| `using lib::string;` (using-declaration) then `string("a")` | rc=0 |
| `lib::string("a")` (qualified, no using) | rc=0 |
| same pattern with the name `f` or `basic_string` or `to_string` | rc=0 |
| same pattern with `wstring` / `u8string` / `u16string` / `u32string` / `u8string_view` | ICE (4) |
| `namespace lib { int string(int); }` (non-template) | rc=0 |

### Real-world hit
Boost.Parser 1.88: `#include <boost/parser/parser.hpp>` + `using namespace boost::parser;` + `auto p = string("a");` crashes the same way (also `decltype(string("a"))`, and `*string("a") | *string("a")`); `using boost::parser::string;` and the qualified `boost::parser::string("a")` compile. Boost 1.88 `libs/parser/test/compile_or_attribute.cpp` and `parser_action_with_params.cpp` crash with the same error under `-fsyntax-only`.

### Dedup (GitHub search, repo:rysana-os/ftlc is:issue, 2027-01-01)
- `"boost/parser"` → 0; `"signal 11" "using namespace"` → #11 (closed, unrelated), #91 (std names in global namespace), #1184 (a function declared after a using declaration and a function template of the same name) — different trigger; `"signal 11" "string("` → none matching.

### Compiler Explorer
https://godbolt.org/z/6jvP3cMeq
