// 16-assignable_from — std::assignable_from<LHS, RHS> (ISO [concept.assignable])
// 引入动机：统一「左值可被赋值」约束（含普通引用赋值语义，非代理引用）。
// 穿透用例：约束模板 + int&/const/代理引用/自定义类型/数组/void 边界。
#include <concepts>
#include <iostream>
#include <type_traits>

struct C { int v; C& operator=(int x) { v = x; return *this; } };
struct A { A& operator=(const A&) = delete; };
struct B { int v = 0; B() = default; B& operator=(const B&) = default; };
struct Proxy { Proxy& operator=(int) { return *this; } operator int() const { return 0; } };
struct VA { VA& operator=(const volatile VA&) { return *this; } };   // only cv-qualified assignment

template <class L, class R> requires std::assignable_from<L&, R> int asg(L l, R r) { l = r; return 1; }

int main() {
  int i = 0; long l = 0; C c{0};
  std::cout << "use=" << asg(i, 5) << ',' << asg(l, 3) << ',' << asg(i, 2.5) << c.v
            << "|as=" << std::assignable_from<int&, int> << std::assignable_from<int&, double>
            << std::assignable_from<long&, int> << std::assignable_from<int&, const int&>
            << std::assignable_from<const int&, int> << std::assignable_from<int, int>
            << std::assignable_from<int&, int&> << std::assignable_from<C&, int>
            << std::assignable_from<C&, C> << std::assignable_from<A&, A>
            << std::assignable_from<B&, B> << std::assignable_from<B&, const B&>
            << std::assignable_from<int[3], int> << std::assignable_from<int&, void*>
            << std::assignable_from<Proxy&, int> << std::assignable_from<int&, void>
            << "|ref=" << std::is_assignable_v<int&, int>
            << "|va=" << std::assignable_from<VA&, VA> << std::is_assignable_v<VA&, VA>
            << '\n';
  return 0;
}
