**Version**: ftlc 0.5.8 / 0.5.9 / 0.5.10 (x64-linux official)
**Flags**: `-std=c++23 -O0`

### Summary
A class deriving from a callable `F` (here `std::string`) and from a type with a conversion function template (`operator unary_fun()`), used in a `sizeof(check(f(1)))` expression, makes ftlc pick `F::operator()` instead of the converted function pointer: `no member named 'operator()' in 'std::string'`. gcc 16.2.0 and clang 22.1.8 accept.

### Minimal repro (10 lines)
```cpp
#include <string>
typedef char no_type; typedef char (&unary_type)[2];
struct any_type { template<class T> any_type(const T&); };
struct unary_binary_ternary { typedef unary_type (*unary_fun)(any_type); operator unary_fun(); };
template<typename F> struct formatter_wrapper : F, unary_binary_ternary { formatter_wrapper(){} };
template<class T> unary_type check(T const&);
template<class F> int impl(){ static formatter_wrapper<F> f; return sizeof(check(f(1))); }
int main(){ return impl<std::string>(); }
```
- ftlc 0.5.10: rc=1 `error: no member named 'operator()' in 'std::string'` (0.5.8/0.5.9 same)
- gcc 16.2.0: rc=0
- clang 22.1.8: rc=0

### Real-world hit
Boost.Regex `boost/regex/v5/regex_format.hpp:917-930` builds `formatter_wrapper<Formatter>` (derives from `Formatter` and `unary_binary_ternary`, which has `operator unary_fun()` / `binary_fun` / `ternary_fun`) and evaluates `sizeof(check_is_formatter(f(m), f(m, out), f(m, out, flags)))`. With `Formatter = std::string` in `regex_replace(const basic_string&, const basic_regex&, const std::string&, match_flag_type)` the substitution should convert `f` to a function pointer; ftlc instead looks for `std::string::operator()` and fails with a `static_assert` location at regex_format.hpp:924/930.

### Dedup (GitHub search, repo:rysana-os/ftlc is:issue, 2027-01-01)
- `"formatter_wrapper"` → 0; `"unary_fun"` → 0; `"regex_format"` → 0; `"no member named" "operator()" string` → #1372/#2006/#241/#92 — none about a derived wrapper choosing `F::operator()` over the converted function pointer.

### Compiler Explorer
https://godbolt.org/z/rfs7Yqbj5
