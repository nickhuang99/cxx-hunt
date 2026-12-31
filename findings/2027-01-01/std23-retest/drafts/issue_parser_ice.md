**Version**: ftlc 0.5.8 / 0.5.9 / 0.5.10 (x64-linux official)
**Flags**: `-std=c++23 -O0`
**Headers**: Boost 1.88.0 `-I` boost root

### Summary
`boost::parser::string(...)` used through a using-directive makes ftlc crash with an internal compiler error (signal 11, exit 4). gcc 16.2.0 and clang 22.1.8 compile the same file cleanly.

### Minimal repro (3 lines)
```cpp
#include <boost/parser/parser.hpp>
using namespace boost::parser;
auto p = string("a");
```
- ftlc 0.5.10: `ftlc: internal compiler error (signal 11)` (exit 4)
- ftlc 0.5.9 / 0.5.8: same crash
- gcc 16.2.0: rc=0
- clang 22.1.8: rc=0

### Variants (all `-std=c++23 -O0`)
| code | ftlc 0.5.10 |
|---|---|
| `using namespace boost::parser; auto p = string("a");` | ICE (4) |
| `using namespace boost::parser; using T = decltype(string("a"));` | ICE (4) |
| `using boost::parser::string; auto p = string("a");` | rc=0 |
| `auto p = boost::parser::string("a");` (qualified, no using-directive) | rc=0 |
| `using namespace boost::parser; auto q = char_("a");` | rc=0 |
| `using namespace boost::parser; auto q = int_;` | rc=0 |
| `using namespace boost::parser; constexpr auto p = *string("a") \| *string("a");` | ICE (4) |

### Real-world hit
Boost 1.88 `libs/parser/test/compile_or_attribute.cpp` and `parser_action_with_params.cpp` crash the same way (`-fsyntax-only`, exit 4).

### Compiler Explorer
https://godbolt.org/z/hn7MYrGq7
