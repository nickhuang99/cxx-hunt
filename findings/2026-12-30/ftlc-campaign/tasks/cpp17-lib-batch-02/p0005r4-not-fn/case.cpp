// P0005R4 + P0358R1 — std::not_fn (perfect-forwarding, constexpr, member pointers)
// ISO: [func.not.fn]; cppreference utility/functional/not_fn.html
#include <functional>
#include <cstdio>
struct S { bool is_even(int x) const { return (x % 2) == 0; } bool flag = true; };
int main(){
  auto gt = [](int x){ return x > 0; };
  auto ng = std::not_fn(gt);
  std::printf("%d %d %d\n", (int)ng(1), (int)ng(0), (int)ng(-5));
  auto nme = std::not_fn(&S::is_even);   // P0358R1 fix: member function pointers
  S s{};
  std::printf("%d %d\n", (int)nme(s, 2), (int)nme(s, 3));
  auto nmd = std::not_fn(&S::flag);      // member object pointer
  std::printf("%d\n", (int)nmd(s));
  auto nn = std::not_fn(std::not_fn(gt)); // double negation
  std::printf("%d %d\n", (int)nn(1), (int)nn(-1));
  // NOTE: C++17 requires constexpr not_fn, but libstdc++ 11/16 guard it with
  // _GLIBCXX20_CONSTEXPR (only constexpr in C++20+), so no constant-expression probe here;
  // runtime-only probe below keeps the case valid for gcc 16.2 / clang 23.1.7 (-std=c++17).
  auto c = std::not_fn([](int x){ return x == 0; });
  std::printf("c=%d %d\n", (int)c(0), (int)c(1));
  // forwarding: rvalue stays an rvalue
  auto fwd = std::not_fn([](int&& x){ return x == 0; });
  std::printf("%d %d\n", (int)fwd(0), (int)fwd(5));
  // returned wrapper is a value (copyable)
  auto cp = ng;
  std::printf("%d\n", (int)cp(7));
  return 0;
}
