// P2448R2 relaxing some constexpr restrictions
#include <cstdio>
constexpr int f(int x) { if (x > 0) return x; return -x; }
// (1) non-constexpr function may appear in a constexpr function body if that path is not evaluated
int g(int);
constexpr int h(int x) { return x ? g(x) : 7; }
// (2) non-literal variables allowed in constexpr function body if that path not evaluated
struct NL { NL() {} ~NL() {} };
constexpr int k(int x) { if (x == 0) { NL n; (void)n; } return x; }
// (3) constexpr function that is never usable as a constant expression (no valid constant path)
constexpr int never(int x) { return x ? g(x) : g(x + 1); }
// (4) goto/label inside a constexpr function body: allowed since C++23 (P2242R3 area) but goto itself
//     is not a constant-evaluable statement, so call it at runtime only
constexpr int lbl(int x) { int r = 0; if (x) goto out; r = 5; out: return r; }
int g(int x) { return x * 10; }
int main() {
  constexpr int a = f(-3);
  constexpr int b = h(0);
  constexpr int c = k(1);
  static_assert(a == 3 && b == 7 && c == 1 && f(4) == 4);
  std::printf("%d %d %d\n", a, b, c);
  std::printf("%d %d %d\n", h(1), k(0), lbl(1));
  std::printf("%d\n", never(3));
}
