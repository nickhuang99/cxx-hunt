**Version**: ftlc 0.5.8 / 0.5.9 / 0.5.10 (x64-linux official); GCC 16.2.0, Clang 22.1.8
**Flags**: `-std=c++23 -O0`

### Summary
A **friend function template** declared inside a class template is a friend only when the `friend` specifier comes **before** the return type. With the other order the declaration is not treated as a friend declaration and the out-of-class definition fails with `'v' is a private member of 'C<int>'`. `[class.friend]` allows the friend-specifier anywhere in the decl-specifier-seq (`int friend f(...)` and `friend int f(...)` are the same declaration).

### Minimal repro (6 lines)
```cpp
template<class K> class C {
  int v = 1;
  template<class K2> int friend f(C<K2> const&);
};
template<class K> int f(C<K> const& a){ return a.v; }
int main(){ C<int> x; return f(x) - 1; }
```
- ftlc 0.5.10: rc=1 `error: 'v' is a private member of 'C<int>'` (0.5.8/0.5.9 identical)
- gcc 16.2.0: rc=0
- clang 22.1.8: rc=0

### Controlled pair (only the word order differs)
| declaration | ftlc | gcc | clang |
|---|---|---|---|
| `template<class K2> friend int f(C<K2> const&);` | 0 | 0 | 0 |
| `template<class K2> int friend f(C<K2> const&);` | 1 | 0 | 0 |

### Variants (`-std=c++23 -O0`)
| code | ftlc | gcc | clang |
|---|---|---|---|
| class template, `template<class K2> bool friend operator==(C<K2> const&, C<K2> const&);` | 1 | 0 | 0 |
| class template, `bool friend operator==(C const&, C const&);` (non-template friend) | 0 | 0 | 0 |
| class template, `template<class K2> friend int f(...)` (specifier first) | 0 | 0 | 0 |

### Real-world hit
Boost.Unordered 1.88 `boost/unordered/concurrent_node_set.hpp:50-52` writes `bool friend operator==(...)`; with ftlc `'table_' is a private member of 'concurrent_node_set<...>'` at line 950 and 7 `libs/unordered/test/cfoa/*` + `libs/unordered/test/unordered/*` files fail.

### Dedup (GitHub search, repo:rysana-os/ftlc is:issue, 2027-01-01)
- `"friend" "return type" class template` → #1703/#1699/#1584/#111/#380/#117/#464 — different cases; `"int friend" "private member"` → #1700/#1322/#2025/#464/#867 — none about the specifier position; `"friend" specifier order` → #260 (unrelated).

### Compiler Explorer
https://godbolt.org/z/61rx7W1cM
