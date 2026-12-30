// P2602R2: poison pills are too toxic (ranges::begin/end/size/rbegin/rend ADL after C++23 change)
#include <ranges>
#include <cstdio>
#include <cstddef>
struct A {
  int a[2] = {1,2};
  friend auto begin(A const& x) -> int const* { return x.a; }
  friend auto end(A const& x) -> int const* { return x.a + 2; }
};
struct B {
  int a[2] = {3,4};
  friend auto begin(B& x) -> int* { return x.a; }
  friend auto end(B& x) -> int* { return x.a + 2; }
};
static_assert(std::ranges::range<A>);
static_assert(std::ranges::range<A const>);
static_assert(std::ranges::range<B>);
static_assert(!std::ranges::range<B const>);
class Test { friend size_t size(Test const&) { return 7; } };
size_t f(Test t) { return std::ranges::size(t); }
int main(){ A x; int s=0; for (int v : x) s+=v; Test t; printf("s=%d sz=%zu\n", s, f(t)); }
