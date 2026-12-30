// repro_min — 07-stack (lib-017)
// std::stack / std::queue have NO constructor taking an arbitrary range: the only
// non-allocator constructors are stack(const Container&) / stack(Container&&) plus
// (since C++23) the iterator-pair and (from_range_t, R&&) ones.
// A std::vector<int> lvalue is NOT convertible to the default Container (std::deque<int>),
// so `std::stack<int> s(v)` is ill-formed: gcc 16.2.0 and clang 23.1.7 both reject it.
// ftlc 0.5.5 accepts it via an unconstrained template constructor
//   template <class C2> requires requires(const C2& x) { x.begin(); x.end(); }
//   explicit stack(const C2& x) : c(x.begin(), x.end()) {}
// (src/rt/prelude/adaptors.hpp:26-27; identical in queue at adaptors.hpp:95-96).
#include <stack>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2}; std::stack<int> s(v);
  std::printf("%zu %d\n", s.size(), s.top()); return 0; }
