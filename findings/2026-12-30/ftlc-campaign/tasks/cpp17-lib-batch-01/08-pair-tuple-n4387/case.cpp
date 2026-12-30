// N4387 — Improving std::pair and std::tuple: converting pair/tuple construction rules.
#include <cstdio>
#include <memory>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>

struct Base { int b; Base(int v) : b(v) {} };
struct Derived : Base { Derived(int v) : Base(v) {} };

int main() {
  // converting pair<U,V> -> pair<T1,T2>
  std::pair<int, std::string> p1(1, "hi");
  std::pair<long, std::string> p2(p1);
  // pair -> tuple
  std::tuple<int, std::string> t1(p1);
  std::tuple<long, std::string> t2(p1);
  // tuple of convertible types from pair
  std::pair<int, int> p4 = std::make_pair(2, 3);
  std::tuple<long, long> t4(p4);
  // move-only pair -> pair / tuple
  std::pair<std::unique_ptr<int>, int> p5(std::make_unique<int>(77), 1);
  std::pair<std::unique_ptr<int>, long> p6(std::move(p5));
  std::tuple<std::unique_ptr<int>, long> t6(std::make_pair(std::make_unique<int>(88), 2));
  // piecewise construction
  std::pair<std::string, std::string> p7(std::piecewise_construct, std::forward_as_tuple(3, 'x'), std::forward_as_tuple(2, 'y'));
  // implicit conversion in copy-init context of tuple
  std::tuple<int, int> t7 = std::make_pair(9, 8);
  // explicit-only constructors must not silently convert
  static_assert(std::is_constructible<std::pair<Base, int>, const std::pair<Derived, int>&>::value, "");
  static_assert(std::is_constructible<std::tuple<long, long>, std::pair<int, int>>::value, "");
  static_assert(!std::is_constructible<std::pair<int, int>, std::tuple<int, int, int>>::value, "size mismatch");
  static_assert(std::tuple_size<std::pair<int, int>>::value == 2, "");
  static_assert(std::tuple_size<std::tuple<int, int>>::value == 2, "");

  std::printf("p2=%ld/%s t1=%d/%s t2=%ld/%s t4=%ld/%ld p6=%d/%ld t6=%d/%ld p7=%s/%s t7=%d/%d\n",
              p2.first, p2.second.c_str(), std::get<0>(t1), std::get<1>(t1).c_str(), std::get<0>(t2), std::get<1>(t2).c_str(),
              std::get<0>(t4), std::get<1>(t4),
              *p6.first, p6.second, *std::get<0>(t6), std::get<1>(t6),
              p7.first.c_str(), p7.second.c_str(), std::get<0>(t7), std::get<1>(t7));
  return 0;
}
