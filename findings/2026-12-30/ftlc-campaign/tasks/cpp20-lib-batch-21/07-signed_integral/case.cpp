// 07-signed_integral — std::signed_integral<T> (ISO [concept.signed])
// 引入动机：integral<T> && is_signed_v<T>，排除 bool 与无符号类型（P0898R3）。
// 穿透用例：约束模板 + char/char8_t/bool/浮点/enum/cv/引用边界。
#include <concepts>
#include <iostream>
#include <type_traits>

static_assert(std::signed_integral<int>);
static_assert(!std::signed_integral<bool>);
static_assert(!std::signed_integral<unsigned int>);

enum E { E0 };

template <std::signed_integral T> T abs2(T x) { return x < 0 ? static_cast<T>(-x) : x; }

int main() {
  std::cout << "use=" << abs2(-3) << ',' << abs2(-4L) << ',' << abs2(short(-1))
            << "|s=" << std::signed_integral<signed char> << std::signed_integral<short>
            << std::signed_integral<int> << std::signed_integral<long> << std::signed_integral<long long>
            << std::signed_integral<char>
            << "|no=" << std::signed_integral<bool> << std::signed_integral<unsigned char>
            << std::signed_integral<unsigned short> << std::signed_integral<unsigned>
            << std::signed_integral<unsigned long> << std::signed_integral<unsigned long long>
            << std::signed_integral<char8_t> << std::signed_integral<char16_t> << std::signed_integral<char32_t>
            << std::signed_integral<wchar_t>
            << std::signed_integral<float> << std::signed_integral<double> << std::signed_integral<long double>
            << std::signed_integral<E> << std::signed_integral<int*> << std::signed_integral<int&>
            << std::signed_integral<void>
            << "|cv=" << std::signed_integral<const int> << std::signed_integral<volatile int>
            << std::signed_integral<const volatile long long>
            << "|eq=" << (std::signed_integral<char> == std::is_signed_v<char>)
            << (std::signed_integral<const int> == std::is_signed_v<const int>)
            << '\n';
  return 0;
}
