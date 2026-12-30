// 06-integral — std::integral<T> (ISO [concept.integral])
// 引入动机：is_integral_v 的 constexpr-concept 版，用于约束模板。
// 穿透用例：约束模板 + 全部标准整型/字符型/枚举/浮点/指针/引用/cv 边界。
#include <concepts>
#include <iostream>
#include <type_traits>

enum E { E0 };
enum class EC { X };

template <std::integral T> T twice(T x) { return static_cast<T>(x + x); }
template <class T> requires std::integral<T> int tag(T) { return 1; }

int main() {
  int v = 21;
  std::cout << "use=" << twice(v) << ',' << twice(3L) << ',' << twice(short(2)) << ','
            << twice((unsigned char)1) << ',' << twice(true) << ',' << tag(1) << tag('c') << tag(1u)
            << "|i=" << std::integral<bool> << std::integral<char> << std::integral<signed char>
            << std::integral<unsigned char> << std::integral<wchar_t> << std::integral<char8_t>
            << std::integral<char16_t> << std::integral<char32_t>
            << std::integral<short> << std::integral<unsigned short> << std::integral<int>
            << std::integral<unsigned> << std::integral<long> << std::integral<unsigned long>
            << std::integral<long long> << std::integral<unsigned long long>
            << "|no=" << std::integral<float> << std::integral<double> << std::integral<long double>
            << std::integral<E> << std::integral<EC> << std::integral<int*> << std::integral<const int*>
            << std::integral<void> << std::integral<int&> << std::integral<int&&> << std::integral<int[3]>
            << std::integral<int()> << std::integral<const volatile int>
            << "|eq=" << (std::integral<int> == std::is_integral_v<int>)
            << (std::integral<E> == std::is_integral_v<E>)
            << (std::integral<const int> == std::is_integral_v<const int>)
            << '\n';
  return 0;
}
