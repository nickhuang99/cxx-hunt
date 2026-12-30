// P0220R1 — std::apply
// ISO: [tuple.apply]; cppreference utility/apply.html
#include <tuple>
#include <utility>
#include <array>
#include <cstdio>
int add3(int a, int b, int c){ return a + b + c; }
struct S { int k = 10; int add(int x) const { return k + x; } };
int main(){
  auto t = std::make_tuple(1, 2, 3);
  std::printf("%d\n", std::apply(add3, t));
  std::printf("%d\n", std::apply([](int a, int b, int c){ return a * b * c; }, t));
  std::pair<int, int> pr{4, 5};
  std::printf("%d\n", std::apply([](int a, int b){ return a - b; }, pr));
  std::array<int, 3> arr{7, 8, 9};
  std::printf("%d\n", std::apply([](int a, int b, int c){ return a + b + c; }, arr));
  S s;
  std::printf("%d %d\n", std::apply(&S::add, std::make_tuple(s, 5)), std::apply(&S::k, std::make_tuple(s)));
  std::printf("%d\n", std::apply([](){ return 42; }, std::make_tuple()));
  constexpr auto ct = std::apply([](int a, int b){ return a + b; }, std::make_tuple(20, 22));
  static_assert(ct == 42, "");
  // apply forwards the tuple value category: rvalue tuple passes rvalues
  std::printf("%d\n", std::apply([](int&& a, const int& b){ return a + b; }, std::make_tuple(2, 3)));
  return 0;
}
