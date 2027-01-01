**Version**: ftlc 0.5.11 (x64-linux official), also 0.5.9 / 0.5.10
**Flags**: `-std=c++23 -O0`

### Summary
The `rdbuf()` member of `std::spanstream`, `std::ispanstream` and `std::ospanstream` is not declared `noexcept` in ftlc's `<spanstream>`. [spanstream.members] gives all three as `basic_spanbuf<CharT, Traits>* rdbuf() const noexcept;` (P0448R4, C++23). gcc 16.2.0 and clang 22.1.8 accept the `static_assert`s below; ftlc rejects them.

### Minimal repro
```cpp
#include <spanstream>
#include <utility>
static_assert(noexcept(std::declval<std::spanstream&>().rdbuf()), "spanstream::rdbuf() must be noexcept");
static_assert(noexcept(std::declval<std::ispanstream&>().rdbuf()), "ispanstream::rdbuf() must be noexcept");
static_assert(noexcept(std::declval<std::ospanstream&>().rdbuf()), "ospanstream::rdbuf() must be noexcept");
int main(){}
```
- gcc 16.2.0: rc=0
- clang 22.1.8 (libstdc++ 16 headers): rc=0
- ftlc 0.5.11: rc=1, `error: static assertion failed: spanstream::rdbuf() must be noexcept` (all three fail; `noexcept(s.rdbuf())` is `false`)

### Standard reference
- [spanstream.members] (`basic_spanstream`): `basic_spanbuf<CharT, Traits>* rdbuf() const noexcept;`
- [ispanstream.members] (`basic_ispanstream`): same
- [ospanstream.members] (`basic_ospanstream`): same
- P0448R4 (C++23 `<spanstream>`). cppreference: `std::basic_spanstream::rdbuf` — "(since C++23) ... noexcept".

### Consequence
Generic code that checks `noexcept(s.rdbuf())` (or relies on the guarantee in a `noexcept` expression) takes the wrong branch / fails its static assertion.

### Dedup
GitHub search `repo:rysana-os/ftlc` for "spanstream" → 2 (#825 closed, `ispanstream::span()` buffer; #826 closed, `spanbuf::seekoff`), neither about noexcept; "rdbuf noexcept" → 0; "spanbuf noexcept" → 0. Related family: #1469 (char_traits noexcept), #1471 (bitset noexcept), both different classes. No duplicate.

### Compiler Explorer
https://godbolt.org/z/dhnYjK1qW
