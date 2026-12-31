Another witness of the same family: the library's `pmr` (std::pmr) is visible as a global name, so a user namespace named `pmr` brought in by a using-directive can no longer be qualified.

### Minimal repro (3 lines)
```cpp
namespace bc { namespace pmr { int x; } }
using namespace bc;
int main(){ return pmr::x; }
```
- ftlc 0.5.8 / 0.5.9 / 0.5.10: rc=1 `error: use of undeclared identifier 'x'` (at `pmr::x`)
- gcc 16.2.0: rc=0
- clang 22.1.8: rc=0

### Scope of the collision
| case | ftlc | gcc |
|---|---|---|
| `bc::pmr` + `using namespace bc; pmr::x` | 1 | 0 |
| same name `zzz` / `views` / `ranges` / `foo` / `chrono` / `filesystem` / `numbers` | 0 | 0 |
| `namespace std { namespace pmr { int y; } }` then `pmr::y` **without** any using | 0 | 1 |
| `::pmr::x` / using-directive inside a function / inside another namespace | 1 | 0 |
| `bc::pmr::x` written qualified | 0 | 0 |

The third row is the tell: ftlc accepts `pmr::y` with no std header included and no using-directive, so `std::pmr` is pre-declared in the global namespace.

### Real-world hit
Boost.Container 1.88: `using namespace boost::container;` in `libs/container/test/pmr_{list,deque,vector,set,map,flat_set,flat_map,devector,stable_vector,small_vector}_test.cpp:20` then `pmr::list_of<int>::type` fails with `'pmr::list_of' does not name a type` (12 test files).

### Compiler Explorer
https://godbolt.org/z/8o4djqMb6

### Same family, second witness: reopening `namespace std` hides the library names
```cpp
#include <vector>
namespace std { int g(){ return (int)sizeof(vector<int>); } }
int main(){ return std::g(); }
```
- ftlc 0.5.8 / 0.5.9 / 0.5.10: rc=1 `error: use of undeclared identifier 'vector'`
- gcc 16.2.0: rc=0, clang 22.1.8: rc=0
- `std::vector<int>` written qualified works (rc=0); `namespace std { }` (empty reopen) suffices to break unqualified `vector` lookup in the rest of the TU; `namespace std { int g(){ return sizeof(string); } }` fails the same way after `#include <string>`.
- Real-world hit: Boost.Histogram 1.88 `libs/histogram/test/std_ostream.hpp:18` reopens `namespace std` and writes `ostream& operator<<(ostream& os, const vector<T>& v)`; 18+ histogram test files then fail with `use of undeclared identifier 'vector'`.
- Compiler Explorer: https://godbolt.org/z/oT4vnzKoY
