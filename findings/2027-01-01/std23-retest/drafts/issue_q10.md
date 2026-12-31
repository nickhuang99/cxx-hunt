**Version**: ftlc 0.5.8 / 0.5.9 / 0.5.10 (x64-linux official); GCC 16.2.0, Clang 22.1.8
**Flags**: `-std=c++23 -O0`

### Summary
A **friend function template** declared inside a class template is friendship **only if the `friend` specifier is written before the return type**. With the other legal order (`template<class K2> int friend f(...)` works; `template<class K2> friend int f(...)` does not) the out-of-class definition fails with `'v' is a private member of 'C<int>'` ([class.friend]/1 allows the friend-specifier anywhere in the decl-specifier-seq).

### Minimal repro (6 lines)
```cpp
template<class K> class C {
  int v = 1;
  template<class K2> friend int f(C<K2> const&);
};
template<class K> int f(C<K> const& a){ return a.v; }
int main(){ C<int> x; return f(x) - 1; }
```
- ftlc 0.5.10: rc=1 `error: 'v' is a private member of 'C<int>'` (0.5.8/0.5.9 identical)
- gcc 16.2.0: rc=0 · clang 22.1.8: rc=0

### Controlled pair (only word order differs)
| declaration | ftlc | gcc | clang |
|---|---|---|---|
| `template<class K2> int friend f(C<K2> const&);` | 0 | 0 | 0 |
| `template<class K2> friend int f(C<K2> const&);` | 1 | 0 | 0 |

Same for `operator==` (`template<class K2> bool friend operator==(...)` accepted, `friend bool` rejected) and `operator!=`.

### Real-world hit
Boost.Unordered 1.88 `boost/unordered/concurrent_node_set.hpp:50-52` uses `bool friend operator==(...)`; `lhs.table_ == rhs.table_` (line 950) then fails `'table_' is a private member of 'concurrent_node_set<...>'`. 7 `libs/unordered/test/cfoa/*` + `libs/unordered/test/unordered/*` files fail on it.

### Compiler Explorer
https://godbolt.org/z/r3K8K95Wb
