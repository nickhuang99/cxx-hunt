// 09-floating_point — std::floating_point<T> (ISO [concept.floating])
// 引入动机：is_floating_point_v 的 concept 版。
// 穿透用例：约束模板 + float/double/long double/cv/enum/整数/引用边界。
#include <concepts>
#include <iostream>
#include <type_traits>

enum E { E0 };

template <std::floating_point T> T half(T x) { return x / T(2); }
template <class T> requires std::floating_point<T> int kind(T) { return 1; }

int main() {
  std::cout << "use=" << half(5.0) << ',' << half(3.0f) << ',' << half(1.0L) << ',' << kind(1.0)
            << "|f=" << std::floating_point<float> << std::floating_point<double>
            << std::floating_point<long double> << std::floating_point<const double>
            << std::floating_point<volatile float> << std::floating_point<const volatile long double>
            << "|no=" << std::floating_point<int> << std::floating_point<bool>
            << std::floating_point<char> << std::floating_point<unsigned long long>
            << std::floating_point<E> << std::floating_point<double*> << std::floating_point<double&>
            << std::floating_point<void>
            << "|eq=" << (std::floating_point<double> == std::is_floating_point_v<double>)
            << (std::floating_point<const long double> == std::is_floating_point_v<const long double>)
            << (std::floating_point<int> == std::is_floating_point_v<int>)
            << '\n';
  return 0;
}
