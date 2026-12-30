# Issue draft — std::queue::operator<=> exists for a non-three_way_comparable Container ([queue.ops]/7 constraint not enforced)

**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)
**Standard**: C++20 [queue.ops]/7 (P1614R2): `template<class T, three_way_comparable Container> constexpr compare_three_way_result_t<Container> operator<=>(const queue<T,Container>& x, const queue<T,Container>& y);` — returns `x.c <=> y.c`. It is constrained on `three_way_comparable Container`.
cppreference: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/queue/operator_cmp.html` (overload (7), `(since C++20)`).

## Minimal repro (`repro_min.cpp`)
```cpp
#include <queue>
#include <deque>
// Container satisfies the queue Container requirements but has NO operator<=> -> not three_way_comparable
struct MyCont {
  std::deque<int> d;
  using value_type = int; using size_type = unsigned long; using reference = int&; using const_reference = const int&;
  int& back() { return d.back(); }  const int& back() const { return d.back(); }
  int& front() { return d.front(); } const int& front() const { return d.front(); }
  bool empty() const { return d.empty(); } size_type size() const { return d.size(); }
  void push_back(const int& x) { d.push_back(x); } void pop_front() { d.pop_front(); }
  friend bool operator==(const MyCont& a, const MyCont& b) { return a.d == b.d; }
  friend bool operator<(const MyCont& a, const MyCont& b) { return a.d < b.d; }
};
int main() {
  std::queue<int, MyCont> a, b;
  a.push(1); b.push(2);
  auto c = a <=> b;      // ill-formed per [queue.ops]/7: MyCont is not three_way_comparable
  return c < 0;
}
```

## Actual vs expected (three-way, -std=c++20 -O0)
| compiler | compile rc | run rc | first line |
|---|---|---|---|
| gcc 16.2.0 | 1 | not_run | `repro_min.cpp:19:14: error: no match for 'operator<=>' (operand types are 'std::queue<int, MyCont>' and 'std::queue<int, MyCont>')` |
| clang 23.1.7 (gcc16 headers) | 1 | not_run | `repro_min.cpp:19:14: error: invalid operands to binary expression ('std::queue<int, MyCont>' and 'std::queue<int, MyCont>')` |
| **ftlc 0.5.5** | **0** | 1 (`c<0` = 1) | no diagnostic; accepted and ran |

## Root cause (ftlc source)
`src/rt/prelude/adaptors.hpp:72-178`: `class queue` defines friend `operator==`, `operator!=`, `operator<`, `operator>`, `operator<=`, `operator>=` but has **no `operator<=>` at all** (grep `<=>` in adaptors.hpp → 0 lines). ftlc's compiler rewrites `a <=> b` for class types lacking `<=>` into a `<`-based comparison (`src/front/parse_exprs.cpp` three_way fallback), so `std::queue<int, MyCont> a<=>b` silently succeeds via the friend `operator<`, even though `std::three_way_comparable<MyCont>` is false (`requires { x <=> y; }` is false for MyCont, confirmed in the probe h2.cpp: `MyCont c1<=>c2` is rejected by gcc/clang and ftlc).
Note the same rewrite behaviour likely affects `std::queue::operator<=>` for types whose Container lacks `<=>` generally; the primary case (`std::queue<int>`, whose Container `std::deque<int>` IS three_way_comparable) works three-way (case.cpp: cc=0 run=0 identical stdout).

## Dedup
See `dedup-search.txt` (5 queries; #1392 is a different defect on `lexicographical_compare_three_way`).
