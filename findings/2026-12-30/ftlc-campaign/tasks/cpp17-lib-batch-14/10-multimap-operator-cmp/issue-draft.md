# issue-draft — NEW candidate: `<=>` accepted under -std=c++17 (token gate + multimap/deque::operator<=>)

**Title**: C++17: `<=>` token and C++20 container `operator<=>` are accepted under -std=c++17

**Version**: ftlc 0.5.5 (x64-linux)  **Flags**: `-std=c++17 -O0` (FTLC_NOCACHE=1)

### Summary
The three-way comparison token `<=>` was introduced in C++20 ([lex.operators], P0515R3) and `operator<=>` for containers in C++20 (P1614R2, [container.ops]). Under `-std=c++17` gcc 16.2.0 and clang 23.1.7 reject both as syntax errors. ftlc accepts `int a=1,b=2; auto c = a <=> b;` (cc=0) and `std::multimap m1<=>m2` / `std::deque a<=>b` (cc=0, runs, result correct: `common_comparison_category`/strong_ordering values) — a missing version gate at the token level.

### Minimal repro
```cpp
int main() { int a = 1, b = 2; auto c = a <=> b; return (int)c; }
```
### Actual vs expected (-std=c++17 -O0)
| compiler | compile rc |
|---|---|
| gcc 16.2.0 | 1 (`error: expected primary-expression before '>' token`) |
| clang 23.1.7 (gcc 16 headers) | 1 (`error: expected expression`) |
| **ftlc 0.5.5** | **0** (accepted, runs) |

### Library face
```cpp
#include <map>
int main(){ std::multimap<int,int> a{{1,1}}, b{{1,2}}; auto d = (a <=> b); return (int)(d < 0); }
```
ftlc cc=0 run=0 output `1`; gcc/clang cc=1.

### Standard reference
- [lex.operators] (<=> added in C++20), P0515R3; [container.ops] operator<=> since C++20 P1614R2; cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/multimap/operator_cmp.html`, `.../deque/operator_cmp.html`.

### Dedup
- `repo:rysana-os/ftlc spaceship` -> 0; `operator<=> C++17` -> 27 (closest #1581: C++20 comparison operators on to_chars_result/from_chars_result/monostate/variant — library entities, not the token; #1404 queue::operator<=> missing — opposite defect); `operator<=> token` -> 14 unrelated. No duplicate.

### Compiler Explorer
(godbolt: gcc 16.2.0 + clang 23.1.8, -std=c++17)
