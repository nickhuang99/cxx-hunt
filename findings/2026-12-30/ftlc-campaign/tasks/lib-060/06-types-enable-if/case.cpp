#include <type_traits>
#include <iostream>
template<typename T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
int f(T x) { return 1; }
template<typename T, typename std::enable_if<std::is_floating_point<T>::value, int>::type = 0>
int f(T x) { return 2; }
int main() {
  std::cout << f(1) << f(1.0) << "\n";
  return (f(1) == 1 && f(1.0) == 2) ? 0 : 1;
}
