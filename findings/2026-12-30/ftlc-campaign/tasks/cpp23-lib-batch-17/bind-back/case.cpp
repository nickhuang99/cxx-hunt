// cpp23-lib-batch-17 / std::bind_back (P2387R3 [func.bind.back] utility/functional Partial function application)
#include <functional>
#include <string>
#include <cstdio>
constexpr int sub(int a, int b, int c) { return a * 100 + b * 10 + c; }
struct Obj { int base = 5; int add(int x, int y) const { return base + x + y; } };
int main() {
  auto f = std::bind_back(sub, 2, 3);
  static_assert(std::is_same_v<decltype(f(1)), int>);
  constexpr int ce = std::bind_back(sub, 2, 3)(1);   // constexpr-callable (P2387R3)
  int r = f(1);
  auto m = std::bind_back(&Obj::add, 10, 20);         // member function pointer + object
  std::printf("r=%d ce=%d mem=%d\n", r, ce, m(Obj{}));
  auto bf = std::bind_front(sub, 1);
  auto bb = std::bind_back(sub, 3);
  std::printf("bf=%d bb=%d\n", bf(2, 3), bb(1, 2));
  std::string s = "a";
  auto cat = std::bind_back([](const std::string& x, const std::string& y) { return x + y; }, s);
  s = "b";                                            // bound argument was copied
  std::printf("cat=%s\n", cat("z").c_str());
}
