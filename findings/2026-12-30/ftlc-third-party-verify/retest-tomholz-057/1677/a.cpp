extern "C" int printf(const char*, ...);
struct M {
  int n = 7, cap = 0;
  char in[16] = {};
  constexpr M() = default;
  constexpr M(M&& o) noexcept { n = o.n; }
  constexpr ~M() { if (cap) printf("destroyed, never constructed: %d %d\n", n, cap); }
};
template <class X> constexpr X same(X x) { return x; }
const M g = same(M{});
int main() { printf("%d %d\n", g.n, g.cap); }
