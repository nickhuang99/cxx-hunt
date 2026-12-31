**Version**: ftlc 0.5.8 / 0.5.9 / 0.5.10 (x64-linux official)
**Flags**: `-std=c++23 -O0`

### Summary
A member function template whose return type is written as `typename store_at<J::value>::t&`, where `store_at` is a member **alias template** defined as `decltype(f<J>(...))` of a class template, is rejected at the call site with `no matching member function for call to 'g(c)'`. The substitution that should succeed fails silently and SFINAE drops the candidate. gcc 16.2.0 and clang 23.1.8 accept it.

### Minimal repro (10 lines)
```cpp
#include <cstddef>
template<std::size_t J> struct store { typedef int t; };
template<std::size_t J> store<J> f(store<J>*);
template<class... T> struct v {
    template<std::size_t J> using store_at = decltype(f<J>((store<J>*)0));
    template<class J> typename store_at<J::value>::t& g(J) { return *(int*)0; }
};
struct c { static constexpr std::size_t value = 0; };
int main(){ v<int> x; return x.g(c()); }
```
- ftlc 0.5.10: rc=1 `error: no matching member function for call to 'g(c)'` (0.5.8/0.5.9 same)
- gcc 16.2.0: rc=0
- clang 23.1.8: rc=0

### Notes
- Replacing the alias with a direct `typename store<J::value>::t&` return type, or a plain `int&` return type, makes it compile (rc=0).
- The pattern is exactly what Boost.Fusion's `vector_data::at_impl` does:
  `template <std::size_t J> using store_at = decltype(store_at_impl<J>(static_cast<vector_data*>(nullptr)));`
  `template <typename J> typename store_at<J::value>::elem_type& at_impl(J) { return store_at<J::value>::elem; }`
- With Boost 1.88, `boost::fusion::vector<int,char> v(1,'a'); boost::fusion::deref(boost::fusion::begin(v));` fails with `no member function named 'at_impl' in 'boost::fusion::vector<int, char>'` (deref_impl.hpp:47).

### Dedup (GitHub search, repo:rysana-os/ftlc is:issue, 2027-01-01)
- `"store_at"` → 0; `"at_impl"` → 0; `"alias template" "decltype" "return type"` → #862 (closed, local member fn ptr) #701 (FTM); `"no matching member function" alias template` → #1829 (two member templates mixed up when defined in another order), #997 (closed, valarray/duration/ratio) — different trigger.

### Compiler Explorer
https://godbolt.org/z/hasc9rso5
