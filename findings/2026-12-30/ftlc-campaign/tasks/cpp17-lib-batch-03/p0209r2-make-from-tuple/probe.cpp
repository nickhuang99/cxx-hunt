// probe: array (tuple-like std::get<N>), std::tie / forward_as_tuple references, explicit ctor
#include <tuple>
#include <array>
#include <utility>
#include <cstdio>
struct P { int a, b; P(int x, int y): a(x), b(y) {} };
struct V { int n; explicit V(double d): n((int)d) {} };
struct R { int& r; R(int& x): r(x) {} };
int main(){
  std::array<int, 2> arr{4, 5};
  auto p = std::make_from_tuple<P>(arr);
  auto q = std::make_from_tuple<P>(std::pair<int,int>{7, 8});
  std::printf("%d %d %d %d\n", p.a, p.b, q.a, q.b);
  int x = 1, y = 2;
  auto v = std::make_from_tuple<V>(std::make_tuple(3.9));
  auto t = std::tie(x, y);
  auto pp = std::make_from_tuple<P>(t);
  std::printf("%d %d %d\n", v.n, pp.a, pp.b);
  return 0;
}
