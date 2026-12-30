// 08-unsigned_integral — std::unsigned_integral<T> (ISO [concept.unsigned])
// 引入动机：integral<T> && !signed_integral<T>，把 bool 也算无符号整型。
// 穿透用例：约束模板 + bool/char8_t/cv/浮点/enum/引用边界。
#include <concepts>
#include <iostream>
#include <type_traits>

static_assert(std::unsigned_integral<bool>);
static_assert(std::unsigned_integral<unsigned>);
static_assert(!std::unsigned_integral<int>);

enum E { E0 };

template <std::unsigned_integral T> T bump(T x) { return static_cast<T>(x + 1); }

int main() {
  std::cout << "use=" << bump(41u) << ',' << bump((unsigned char)1) << ',' << bump(false)
            << "|u=" << std::unsigned_integral<bool> << std::unsigned_integral<unsigned char>
            << std::unsigned_integral<unsigned short> << std::unsigned_integral<unsigned>
            << std::unsigned_integral<unsigned long> << std::unsigned_integral<unsigned long long>
            << std::unsigned_integral<char8_t> << std::unsigned_integral<char16_t>
            << std::unsigned_integral<char32_t> << std::unsigned_integral<wchar_t>
            << std::unsigned_integral<char>
            << "|no=" << std::unsigned_integral<signed char> << std::unsigned_integral<short>
            << std::unsigned_integral<int> << std::unsigned_integral<long>
            << std::unsigned_integral<long long>
            << std::unsigned_integral<float> << std::unsigned_integral<double>
            << std::unsigned_integral<E> << std::unsigned_integral<int*> << std::unsigned_integral<int&>
            << std::unsigned_integral<void>
            << "|cv=" << std::unsigned_integral<const unsigned> << std::unsigned_integral<volatile unsigned char>
            << "|eq=" << (std::unsigned_integral<char> == !std::is_signed_v<char>)
            << (std::unsigned_integral<bool> == !std::is_signed_v<bool>)
            << '\n';
  return 0;
}
