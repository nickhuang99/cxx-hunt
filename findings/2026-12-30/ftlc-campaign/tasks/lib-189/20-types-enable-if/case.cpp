#include <type_traits>
#include <iostream>
template <class T, class = void> struct has_foo : std::false_type {};
template <class T> struct has_foo<T, typename std::enable_if<std::is_integral<T>::value>::type> : std::true_type {};
int main() {
  std::cout << has_foo<int>::value << has_foo<double>::value << "\n";
  return (has_foo<int>::value && !has_foo<double>::value) ? 0 : 1;
}
