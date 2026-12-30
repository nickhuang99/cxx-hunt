// 04-common_reference_with — std::common_reference_with<T,U> (ISO [concept.commonref])
// 引入动机：要求两个类型有一个共同引用类型，可被两者隐式转换（P0898R3）。
// 穿透用例：约束模板 + 引用/派生/指针/数组/void 边界（反例内嵌）。
#include <concepts>
#include <iostream>
#include <type_traits>

struct B {};
struct D : B {};
struct A1 {};
struct A2 {};

template <std::common_reference_with<int> T> int take(T v) { return static_cast<int>(v) + 1; }

int main() {
  int i = 0; long l = 0; short s = 0;
  B b; D d; B* pb = &b; D* pd = &d; (void)pb; (void)pd;
  std::cout << "use=" << take(i) << ',' << take(l) << ',' << take(s) << ',' << take(3.5)
            << "|crw=" << std::common_reference_with<int&, long&>
            << std::common_reference_with<const int&, int>
            << std::common_reference_with<int&, const int&>
            << std::common_reference_with<int, long>
            << std::common_reference_with<int, double>
            << std::common_reference_with<int, void*>
            << std::common_reference_with<B&, D&>
            << std::common_reference_with<D&, B&>
            << std::common_reference_with<B, D>
            << std::common_reference_with<D, B>
            << std::common_reference_with<B*, D*>
            << std::common_reference_with<D*, B*>
            << std::common_reference_with<A1*, A2*>
            << std::common_reference_with<int, const int>
            << std::common_reference_with<int, const int&>
            << std::common_reference_with<const int&, int&>
            << std::common_reference_with<void, void>
            << std::common_reference_with<int, void>
            << "|sym=" << std::same_as<std::common_reference_t<int&, long&>, std::common_reference_t<long&, int&>>
            << std::same_as<std::common_reference_t<B&, D&>, std::common_reference_t<D&, B&>>
            << "|crt=" << std::is_same_v<std::common_reference_t<int&, const int&>, const int&>
            << std::is_same_v<std::common_reference_t<int&&, const int&>, const int&>
            << '\n';
  return 0;
}
