// N4169 — std::invoke: uniform call syntax for member pointers, functors, free functions, smart pointers.
#include <cstdio>
#include <functional>
#include <memory>
#include <string>
#include <type_traits>
#include <utility>

struct Obj {
  int x = 7;
  int add(int a, int b) const { return x + a + b; }
  void set(int v) { x = v; }
  static int twice(int v) { return 2 * v; }
};
int freef(int a) { return a * 2; }
struct Functor { int operator()(int a) const { return a + 1; } };
struct RValOnly {
  int operator()() & { return 1; }
  int operator()() && { return 2; }
};

int main() {
  Obj o;
  int (Obj::*pmf)(int, int) const = &Obj::add;
  void (Obj::*pset)(int) = &Obj::set;
  int Obj::*pmd = &Obj::x;
  std::unique_ptr<Obj> up(new Obj);

  static_assert(std::is_invocable<decltype(pmf), Obj&, int, int>::value, "");
  static_assert(std::is_invocable<decltype(freef), int>::value, "");
  static_assert(!std::is_invocable<decltype(freef), std::string>::value, "");
  static_assert(std::is_invocable<decltype(pmd), Obj&>::value, "");
  static_assert(!std::is_invocable<int>::value, "int is not callable");

  std::invoke(pset, o, 10);
  std::invoke(pmd, o) = 42;
  int r1 = std::invoke(pmf, o, 1, 2);
  int r2 = std::invoke(pmf, &o, 1, 2);
  int r3 = std::invoke(pmf, std::ref(o), 1, 2);
  int r4 = std::invoke(pmf, up, 3, 4);
  int r5 = std::invoke(pmf, std::cref(o), 1, 1);
  int r6 = std::invoke(freef, 21);
  int r7 = std::invoke(Functor{}, 41);
  int r8 = std::invoke([](int a, int b) { return a * b; }, 6, 7);
  int r9 = std::invoke(&Obj::twice, 5);
  int r10 = std::invoke(pmd, *up);
  int rv_l = std::invoke(RValOnly{});
  std::printf("r=%d,%d,%d,%d,%d,%d,%d,%d,%d,%d x=%d rv=%d\n", r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, std::invoke(pmd, o), rv_l);
  return 0;
}
