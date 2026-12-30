// 10-swappable — std::swappable / std::swappable_with / std::swappable_with<const T, const T> (ISO [concept.swappable])
// 引入动机：统一 swap 约束（可交换<const T,T> 等），支持 ADL swap 与 const 边界。
#include <concepts>
#include <iostream>
#include <type_traits>
#include <utility>

namespace ns {
struct S { int v; };
void swap(S& a, S& b) noexcept { int t = a.v; a.v = b.v; b.v = t; }
struct NSw { int v; };            // 无 ADL swap、无移动赋值 → 不可交换
struct Dup { Dup& operator=(const Dup&) = delete; };
}
struct TD { ~TD() noexcept(false) {} };   // potentially-throwing dtor -> move_constructible<TD> == false
namespace ns {
}

template <std::swappable T> void flip(T& a, T& b) { using std::swap; swap(a, b); }
template <class T> requires std::swappable_with<T&, T&> void flip2(T& a, T& b) { std::swap(a, b); }

int main() {
  int a = 1, b = 2; flip(a, b);
  long c = 3, d = 4; flip(c, d);
  ns::S s1{5}, s2{6}; flip2(s1, s2);
  ns::NSw n1{7}, n2{8}; using std::swap;
  std::cout << "use=" << a << ',' << b << ',' << c << ',' << d << ',' << s1.v << ',' << s2.v
            << "|sw=" << std::swappable<int> << std::swappable<long&> << std::swappable<int&>
            << std::swappable<const int> << std::swappable<int&&>
            << std::swappable<ns::S> << std::swappable<ns::NSw> << std::swappable<ns::Dup>
            << "|with=" << std::swappable_with<int&, int&> << std::swappable_with<int&, long&>
            << std::swappable_with<const int&, int&> << std::swappable_with<ns::S&, ns::S&>
            << std::swappable_with<ns::NSw&, ns::NSw&> << std::swappable_with<int, int>
            << "|td=" << std::swappable<TD> << std::swappable_with<TD&, TD&> << std::swappable<TD[2]>
            << "|adl=" << (std::swappable<ns::S> == 1)
            << "|no=" << (std::swappable<const int> == 0)
            << '\n';
  (void)n1; (void)n2;
  return 0;
}
