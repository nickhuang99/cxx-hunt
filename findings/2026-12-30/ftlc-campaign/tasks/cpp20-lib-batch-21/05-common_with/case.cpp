// 05-common_with — std::common_with<T,U> (ISO [concept.common])
// 引入动机：要求两类型有共同类型(common_type)且值可落入共同的 common_reference。
// 穿透用例：约束模板 + 派生/不同指针/无关类型边界。
#include <concepts>
#include <iostream>
#include <type_traits>

struct B {};
struct D : B {};
struct A1 {};
struct A2 {};

template <std::common_with<int> T> int take(T v) { return static_cast<int>(v) + 1; }

int main() {
  int i = 0; long l = 0; short s = 0;
  B b; D d; B* pb = &b; D* pd = &d; (void)pb; (void)pd;
  std::cout << "use=" << take(i) << ',' << take(l) << ',' << take(s) << ',' << take(3.5)
            << "|cw=" << std::common_with<int, long>
            << std::common_with<int, double>
            << std::common_with<B, D>
            << std::common_with<D, B>
            << std::common_with<B&, D&>
            << std::common_with<B*, D*>
            << std::common_with<A1*, A2*>
            << std::common_with<int, void*>
            << std::common_with<A1, A2>
            << std::common_with<int, const int>
            << std::common_with<int&, int&>
            << std::common_with<void, void>
            << "|ct=" << std::is_same_v<std::common_type_t<int, long>, long>
            << std::is_same_v<std::common_type_t<B, D>, B>
            << std::is_same_v<std::common_type_t<int&, long&>, long>
            << "|sym=" << std::same_as<std::common_type_t<int, long>, std::common_type_t<long, int>>
            << std::same_as<std::common_type_t<B, D>, std::common_type_t<D, B>>
            << '\n';
  return 0;
}
