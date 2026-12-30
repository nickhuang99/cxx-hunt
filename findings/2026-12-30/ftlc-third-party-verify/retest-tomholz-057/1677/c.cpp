extern "C" int printf(const char*, ...);
int live = 0;
struct M {
  int n = 7;
  constexpr M() { }
  constexpr M(M&& o) noexcept { n = o.n; }
  ~M() { printf("dtor n=%d\n", n); }
};
template <class X> constexpr X same(X x) { return x; }
const M g = same(M{});
int main() { printf("main %d\n", g.n); }
