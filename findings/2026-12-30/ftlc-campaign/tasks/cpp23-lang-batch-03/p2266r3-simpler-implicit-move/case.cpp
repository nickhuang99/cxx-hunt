// P2266R3 simpler implicit move
#include <cstdio>
#include <utility>
struct S {
  int v;
  S(int x): v(x) {}
  S(S&& o) noexcept : v(o.v) { o.v = -1; }
  S(const S&) = delete;
  S& operator=(const S&) = delete;
  S& operator=(S&&) = delete;
};
S by_value(S s) { return s; }              // C++23: implicit move from parameter s despite deleted copy
S&& by_rref(S&& r) { return r; }           // C++23: r is an xvalue here
struct W { S s; W(int x): s(x) {} W(W&&) = default; W(const W&) = delete; };
W&& wrap(W&& w) { return std::move(w); }
int main() {
  S a(1);
  S b = by_value(S(2));
  std::printf("%d\n", b.v);
  S&& c = by_rref(S(3));
  std::printf("%d\n", c.v);
  S d = std::move(a);                       // moved-from a.v == -1
  std::printf("%d %d\n", d.v, a.v);
  W w = wrap(W(4));
  std::printf("%d\n", w.s.v);
}
